# Adversarial self-review — Erdős #538 exact table

Reviewer: same AI agent (depth limit prevented an independent reviewer
subagent); the parent should commission a no-verdict adversarial review.
Checks performed against the claim as stated in README.md:

1. **Statement match.** erdosproblems.com/538: at most r solutions to
   m = pa, p prime, a ∈ A, for any m. Solutions are pairs (p,a); a
   determines p = m/a, so r+1 solutions give r+1 distinct elements of A
   with m/a prime — exactly the forbidden (r+1)-sets used. No condition
   p ≤ N is imposed by the problem, and none is imposed here (p ranges
   over all prime divisors of m ≤ N², and the m < N² lemma bounds the
   search). A ⊆ {1,…,N} includes a=1; 1 is never deleted in the table,
   consistent with 1 lying in no forbidden set for r=2,3 at N≤200
   (checked by the enumerator, not assumed).

2. **The m < N² lemma.** S = {a₁<…<a_{r+1}}, m/a prime for all a ∈ S.
   p := m/a_{r+1} is prime; m/a_r = p·a_{r+1}/a_r is prime and a_r |
   p·a_{r+1}. If p ∤ a_r then gcd(a_r,p)=1, so a_r | a_{r+1},
   a_{r+1} = t·a_r with t ≥ 2, and m/a_r = p·t is composite —
   contradiction. Hence p | a_r, p ≤ a_r ≤ N−1, m = p·a_{r+1} < N².
   Edge cases: r+1 ≥ 3 so a_r exists; a_r < a_{r+1} strict. The verifier
   independently counts representations directly for all m ≤ N² and
   agrees with admissibility of every row.

3. **Deletion equivalence.** Maximizing Σ_{a∈A}1/a over admissible A =
   H_N − min deletion cost hitting every forbidden set. Exact rational
   values in the table are recomputed by verify.py from the deleted sets.

4. **Branch-and-bound soundness.** Branching deletes one element of an
   uncovered forbidden set (exhaustive). Packing bound: disjoint
   uncovered forbidden sets need distinct deletions, each at least the
   set's minimum weight W[max element] (weights 1/n decreasing in n).
   Pruning only when cost + bound ≥ incumbent. If a strictly cheaper
   deletion set were found, exact_bb prints FAIL and exits nonzero
   (best is compared against the incumbent at the end); certify.py
   aborts on any non-CERTIFIED row. Incumbent is checked to hit every
   forbidden set before searching.

5. **Arithmetic.** Weights scaled by L = lcm(1,…,N) via prime powers;
   L/n exactness asserted (remainder 0). 512-bit limbs with overflow
   checks on every add/multiply; at N=200, L has 298 bits and any
   deletion cost < H₂₀₀·L < 6L < 2³⁰¹, far inside 512 bits. The MILP
   (floating point) only proposes candidates.

6. **Anchors / controls.** r=2 values N≤18 match the July 2026 working
   report exactly; brute force over all subsets agrees for N≤20, r=2,3;
   {6,10,15} (r=2, m=30) and {30,42,70,105} (r=3, m=210) are rejected;
   re-adding any deleted element at N=200 breaks admissibility;
   monotonicity in N holds row by row.

7. **Novelty / status caveats.** Search dated 2026-12-23 found exact
   M₂ only to N=18 (July 2026) and no exact M₃ table; a 2026-12-20
   unrefereed asymptotic-formula claim exists and is disclosed, not
   used. The matching order Θ_r(log N/log log N) is prior 2026 work.
   This table does not determine the leading constant, does not solve
   #538, and no prize is claimed (none found attached to #538).
   Uniqueness of optimizers is not claimed.

Residual risks: a forbidden-set enumeration bug shared by milp_table.py
and exact_bb.c would not be caught by certify.py, but verify.py counts
representations by a direct independent method (all m ≤ N², all prime
multiples of elements of A) and brute force N≤20 uses a third code path;
all agree. SHA256SUMS pins the published files.
