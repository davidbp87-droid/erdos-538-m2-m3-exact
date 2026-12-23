#!/usr/bin/env python3
"""Independent verifier (stdlib only) for table200.json.

Checks, without using the MILP or the branch-and-bound code:
  * every row's set A = {1..N} \\ deleted has the claimed exact value;
  * admissibility: every m <= N^2 has at most r representations m = p*a,
    p prime, a in A (m > N^2 cannot have r+1 representations: see README);
  * monotonicity of M_r(N) in N;
  * anchors: r=2, N<=18 values from the July 2026 working report
    (erdosproblemaday.com/report/538);
  * brute-force optimum for N<=20, r=2,3 over all subsets;
  * mutation controls: {6,10,15} inadmissible for r=2 (m=30),
    {30,42,70,105} inadmissible for r=3 (m=210), and re-adding any deleted
    element at N=200 breaks admissibility;
  * first obstructions: deleted empty for r=2, N<15 and r=3, N<105,
    nonempty at N=15 / N=105.
Optimality itself is certified by exact_bb.c (see certify.py).
"""
import json
from fractions import Fraction
from itertools import combinations

ANCHORS_R2 = {  # July 2026 working report, exact M_2(N), N=2..18
    2: Fraction(3, 2), 3: Fraction(11, 6), 4: Fraction(25, 12),
    5: Fraction(137, 60), 6: Fraction(49, 20), 7: Fraction(363, 140),
    8: Fraction(761, 280), 9: Fraction(7129, 2520),
    10: Fraction(7381, 2520), 11: Fraction(83711, 27720),
    12: Fraction(86021, 27720), 13: Fraction(1145993, 360360),
    14: Fraction(1171733, 360360), 15: Fraction(1171733, 360360),
    16: Fraction(2388511, 720720), 17: Fraction(41325407, 12252240),
    18: Fraction(4667343, 1361360),
}


def primes_upto(n):
    sieve = bytearray(b"\x01") * (n + 1)
    sieve[0:2] = b"\x00\x00"
    for i in range(2, int(n ** 0.5) + 1):
        if sieve[i]:
            sieve[i * i::i] = b"\x00" * len(sieve[i * i::i])
    return [i for i in range(n + 1) if sieve[i]]


def max_reps(A, N):
    """Max over m<=N^2 of #{(p,a): p prime, a in A, p*a=m}, counted directly."""
    counts = {}
    primes = primes_upto(N * N)
    for a in A:
        for p in primes:
            m = p * a
            if m > N * N:
                break
            counts[m] = counts.get(m, 0) + 1
    return max(counts.values(), default=0)


def admissible(A, r):
    return max_reps(A, max(A) if A else 1) <= r


def main():
    table = json.load(open("table200.json"))
    for r in (2, 3):
        rows = table[str(r)]
        assert [row["N"] for row in rows] == list(range(1, 201))
        prev = Fraction(0)
        for row in rows:
            N = row["N"]
            A = [n for n in range(1, N + 1) if n not in row["deleted"]]
            val = sum(Fraction(1, n) for n in A)
            assert val == Fraction(row["value_num"], row["value_den"]), (r, N)
            assert val >= prev, (r, N, "monotonicity")
            prev = val
            assert max_reps(A, N) <= r, (r, N, "inadmissible")
        print(f"r={r}: 200 rows admissible, exact values, monotone; "
              f"M_{r}(200) = {float(prev):.12f}")

    for N, v in ANCHORS_R2.items():
        row = table["2"][N - 1]
        assert Fraction(row["value_num"], row["value_den"]) == v, N
    print("anchors r=2 N<=18 match July 2026 report")

    # brute force N<=20 (forbidden (r+1)-sets inside [20], from m<=400)
    for r in (2, 3):
        forb = set()
        for m in range(2, 401):
            reps = [m // p for p in primes_upto(400)
                    if m % p == 0 and m // p <= 20]
            if len(reps) > r:
                forb.update(combinations(sorted(set(reps)), r + 1))
        forb_masks = [sum(1 << (a - 1) for a in s) for s in forb]
        best = {N: Fraction(0) for N in range(1, 21)}
        for mask in range(1, 1 << 20):
            if any(mask & f == f for f in forb_masks):
                continue
            A = [n + 1 for n in range(20) if mask >> n & 1]
            val = sum(Fraction(1, n) for n in A)
            for N in range(max(A), 21):
                if val > best[N]:
                    best[N] = val
        for N in range(1, 21):
            row = table[str(r)][N - 1]
            assert Fraction(row["value_num"], row["value_den"]) == best[N], (r, N)
    print("brute force N<=20 agrees for r=2,3")

    assert not admissible([6, 10, 15], 2)
    assert not admissible([30, 42, 70, 105], 3)
    for r in (2, 3):
        row = table[str(r)][199]
        A = [n for n in range(1, 201) if n not in row["deleted"]]
        for d in row["deleted"]:
            assert not admissible(sorted(A + [d]), r), (r, d)
    print("mutation controls pass")

    assert all(not table["2"][N - 1]["deleted"] for N in range(1, 15))
    assert table["2"][14]["deleted"]
    assert all(not table["3"][N - 1]["deleted"] for N in range(1, 105))
    assert table["3"][104]["deleted"] == [105]
    print("first obstructions at N=15 (r=2) and N=105 (r=3)")
    print("ALL CHECKS PASS")


if __name__ == "__main__":
    main()
