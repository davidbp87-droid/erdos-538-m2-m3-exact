/* Exact branch-and-bound certification for Erdős #538 finite values.
 *
 * M_r(N) = max sum_{a in A} 1/a, A subset {1..N}, every m has at most r
 * representations m = p*a with p prime, a in A.
 *
 * Equivalent deletion form: minimise sum_{n not in A} 1/n subject to deleting
 * at least one element of every forbidden (r+1)-set S such that some m has
 * m/a prime for every a in S.  Such an S has a common m < N^2: writing
 * S = {a_1 < ... < a_{r+1}} and p = m/a_{r+1} (prime), m/a_r = p*a_{r+1}/a_r
 * prime forces p | a_r (else a_r | a_{r+1} and m/a_r is composite), so
 * p <= a_r < N and m = p*a_{r+1} < N^2.  Hence enumerating m <= N^2 finds
 * every forbidden set.
 *
 * Weights 1/n are scaled by L = lcm(1..N) and held as exact 512-bit
 * integers (for N <= 200, ln L = psi(N) < 210, so L < 2^303 and any
 * deletion cost < 6L < 2^306; overflow is checked).  Branching deletes one
 * element of an uncovered forbidden set; pruning uses a packing lower
 * bound (pairwise disjoint uncovered forbidden sets each force a deletion
 * of at least their minimum weight).  The incumbent deleted set is passed
 * on the command line and checked to hit every forbidden set; the search
 * proves no strictly cheaper deletion set exists.
 *
 * Usage: exact_bb r N deleted_csv   (deleted_csv = "-" if empty)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define LIMBS 8
typedef struct { uint64_t v[LIMBS]; } Big;

static void big_zero(Big *a){ memset(a,0,sizeof *a); }
static int big_cmp(const Big *a,const Big *b){
    for(int i=LIMBS-1;i>=0;i--){ if(a->v[i]!=b->v[i]) return a->v[i]>b->v[i]?1:-1; }
    return 0;
}
static void big_add(Big *out,const Big *a,const Big *b){
    unsigned __int128 carry=0;
    for(int i=0;i<LIMBS;i++){
        unsigned __int128 s=(unsigned __int128)a->v[i]+b->v[i]+carry;
        out->v[i]=(uint64_t)s; carry=s>>64;
    }
    if(carry){ fprintf(stderr,"overflow in big_add\n"); exit(2); }
}
static void big_mul_small(Big *a,uint64_t m){
    unsigned __int128 carry=0;
    for(int i=0;i<LIMBS;i++){
        unsigned __int128 s=(unsigned __int128)a->v[i]*m+carry;
        a->v[i]=(uint64_t)s; carry=s>>64;
    }
    if(carry){ fprintf(stderr,"overflow in big_mul_small\n"); exit(2); }
}
static uint64_t big_div_small(Big *out,const Big *a,uint64_t d){
    unsigned __int128 rem=0;
    for(int i=LIMBS-1;i>=0;i--){
        unsigned __int128 cur=(rem<<64)|a->v[i];
        out->v[i]=(uint64_t)(cur/d); rem=cur%d;
    }
    return (uint64_t)rem;
}

static int R,N;
static int bad[100000][8];   /* forbidden sets, size R+1 <= 8 */
static int nbad=0;
static Big W[1001];          /* scaled weights, n<=1000 */
static Big best;
static int deleted_[1001];
static long long nodes=0;

static int is_prime(int x){
    if(x<2) return 0;
    for(int p=2;p*p<=x;p++) if(x%p==0) return 0;
    return 1;
}

static void gen_bad(void){
    int reps[64];
    int M=N*N;
    int *spf=calloc(M+1,sizeof(int));
    for(int i=2;i<=M;i++) if(!spf[i]){ spf[i]=i; if((long long)i*i<=M) for(int j=i*i;j<=M;j+=i) if(!spf[j]) spf[j]=i; }
    for(int m=2;m<=M;m++){
        int nr=0; int x=m;
        while(x>1){ int p=spf[x]?spf[x]:x; int a=m/p; if(a<=N) reps[nr++]=a; while(x%p==0) x/=p; }
        if(nr<=R) continue;
        /* all (R+1)-subsets of reps (reps are distinct, decreasing in p) */
        int idx[8]; for(int i=0;i<R+1;i++) idx[i]=i;
        for(;;){
            if(nbad>=100000){ fprintf(stderr,"too many forbidden sets\n"); exit(2); }
            int s[8]; for(int i=0;i<R+1;i++) s[i]=reps[idx[i]];
            /* sort ascending */
            for(int i=0;i<R+1;i++) for(int j=i+1;j<R+1;j++)
                if(s[j]<s[i]){ int t=s[i];s[i]=s[j];s[j]=t; }
            int dup=0;
            for(int i=0;i<nbad && !dup;i++){
                dup=1; for(int j=0;j<R+1;j++) if(bad[i][j]!=s[j]) dup=0;
            }
            if(!dup){ for(int j=0;j<R+1;j++) bad[nbad][j]=s[j]; nbad++; }
            int i=R; while(i>=0 && idx[i]==nr-R-1+i) i--;
            if(i<0) break;
            idx[i]++; for(int j=i+1;j<R+1;j++) idx[j]=idx[j-1]+1;
        }
    }
}

static int *unc_buf[256];
static void rec(Big cost,int depth){
    nodes++;
    if(big_cmp(&cost,&best)>=0) return;
    /* collect uncovered sets */
    int *unc=unc_buf[depth]; int nu=0;
    for(int i=0;i<nbad;i++){
        int hit=0;
        for(int j=0;j<R+1;j++) if(deleted_[bad[i][j]]){ hit=1; break; }
        if(!hit) unc[nu++]=i;
    }
    if(nu==0){ best=cost; return; }
    /* packing lower bound: greedy disjoint, largest min-weight first.
       min weight of a set = W[max element]; sort by max element ascending. */
    for(int i=0;i<nu;i++) for(int j=i+1;j<nu;j++)
        if(bad[unc[j]][R]<bad[unc[i]][R]){ int t=unc[i];unc[i]=unc[j];unc[j]=t; }
    static int used[1001]; memset(used,0,sizeof used);
    Big lb=cost;
    for(int i=0;i<nu;i++){
        int *s=bad[unc[i]]; int clash=0;
        for(int j=0;j<R+1;j++) if(used[s[j]]) clash=1;
        if(clash) continue;
        for(int j=0;j<R+1;j++) used[s[j]]=1;
        Big tmp; big_add(&tmp,&lb,&W[s[R]]); lb=tmp;
        if(big_cmp(&lb,&best)>=0) return;
    }
    /* branch on first uncovered set (largest min weight), cheapest first */
    int *s=bad[unc[0]];
    for(int j=R;j>=0;j--){
        int a=s[j]; deleted_[a]=1;
        Big nc; big_add(&nc,&cost,&W[a]);
        rec(nc,depth+1);
        deleted_[a]=0;
    }
}

int main(int argc,char **argv){
    if(argc!=4){ fprintf(stderr,"usage: exact_bb r N deleted_csv\n"); return 2; }
    R=atoi(argv[1]); N=atoi(argv[2]);
    if(R<2||R>7||N<1||N>1000){ fprintf(stderr,"bad r/N\n"); return 2; }
    gen_bad();
    /* L = lcm(1..N) via prime powers */
    Big L; big_zero(&L); L.v[0]=1;
    for(int p=2;p<=N;p++) if(is_prime(p)){
        long long q=p; while(q*p<=N) q*=p;
        big_mul_small(&L,(uint64_t)q);
    }
    for(int n=1;n<=N;n++)
        if(big_div_small(&W[n],&L,(uint64_t)n)!=0){
            fprintf(stderr,"L not divisible by %d\n",n); return 2;
        }
    /* incumbent */
    big_zero(&best);
    if(strcmp(argv[3],"-")!=0){
        char *save=NULL;
        for(char *tok=strtok_r(argv[3],",",&save);tok;tok=strtok_r(NULL,",",&save)){
            int a=atoi(tok);
            if(a<1||a>N||deleted_[a]){ fprintf(stderr,"bad incumbent\n"); return 2; }
            deleted_[a]=1;
            Big tmp; big_add(&tmp,&best,&W[a]); best=tmp;
        }
    }
    for(int i=0;i<nbad;i++){
        int hit=0;
        for(int j=0;j<R+1;j++) if(deleted_[bad[i][j]]) hit=1;
        if(!hit){ fprintf(stderr,"incumbent misses forbidden set\n"); return 1; }
    }
    Big incumbent=best;
    memset(deleted_,0,sizeof deleted_);
    Big zero; big_zero(&zero);
    for(int i=0;i<256;i++) unc_buf[i]=malloc(sizeof(int)*(nbad?nbad:1));
    rec(zero,0);
    if(big_cmp(&best,&incumbent)<0){
        printf("FAIL r=%d N=%d cheaper deletion set exists\n",R,N); return 1;
    }
    printf("CERTIFIED r=%d N=%d bad=%d nodes=%lld\n",R,N,nbad,nodes);
    return 0;
}
