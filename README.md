# Erdős Problem #538 — exact values of M₂(N) and M₃(N) for N ≤ 200

**Finite partial result. Erdős #538 is not solved by this work; no prize is
claimed or, to our knowledge, attached to it.**

## Problem

Let r ≥ 2 and suppose A ⊆ {1,…,N} is such that, for any m, there are at most
r solutions to m = pa with p prime and a ∈ A. Give the best possible upper
bound for Σ_{n∈A} 1/n. (erdosproblems.com/538, after Erdős [Er73].) Erdős
observed Σ_{n∈A} 1/n ≪ r log N / log log N; the matching order
Θ_r(log N / log log N) for fixed r was established in 2026 (Snyder's cap-two
construction; Lean-checked matching-order statement in Formal Conjectures;
see the July 2026 working report at erdosproblemaday.com/report/538). The
leading constant / sharp dependence on r remains open, as does every exact
finite value M_r(N) := max Σ_{a∈A} 1/a in general.

## Result

Exact values of **M₂(N) and M₃(N) for every 1 ≤ N ≤ 200**, with an explicit
maximizing set for each (given as the deleted complement in `table200.json`).
In particular

- M₂(100) ≈ 4.784333915215, deleted {6,30,35,42,55,60,65,66,70,77,78,84,85,91,95};
- M₂(200) ≈ 5.267376127293, deleted
  {6,30,35,42,55,60,65,66,70,77,78,84,85,91,95,102,105,110,114,115,119,120,
   130,132,133,135,138,140,143,145,154,155,156,161,165,168,170,174,182,185,
   186,187,189,190,195};
- M₃(N) = H_N for N ≤ 104 (first obstruction at N=105: 210 = 7·30 = 5·42 =
  3·70 = 2·105), and M₃(200) ≈ 5.857318327409, deleted {105,165,195}.

Prior exact records found in a literature search on 2026-12-23: exact M₂(N)
for N ≤ 18 in the July 2026 working report (our table agrees there; first
obstruction at N=15, 30 = 5·6 = 3·10 = 2·15). No exact table beyond N=18,
and no exact M₃ table, was found in that search; novelty beyond that is
claimed only with this caveat. Uniqueness of optimizers is **not** claimed.
A December 2026 unrefereed claim of a full asymptotic formula for M_r(N)
(Delphi/Palomar registry, 2026-12-20) was noted; it does not give exact
finite values and is neither used nor assessed here.

## Method (exactness)

A is inadmissible iff it contains a forbidden (r+1)-set S = {a₁<…<a_{r+1}}
with some m such that m/a is prime for every a ∈ S. Any such m satisfies
m < N²: with p = m/a_{r+1} prime, m/a_r = p·a_{r+1}/a_r prime forces
p | a_r (otherwise a_r | a_{r+1} and m/a_r is composite), so p ≤ a_r < N and
m = p·a_{r+1} < N². Hence enumerating m ≤ N² finds every forbidden set.
Maximizing Σ1/n is then equivalent to minimizing the deletion cost
Σ_{n∉A} 1/n subject to deleting at least one element of every forbidden set
(a weighted (r+1)-uniform hitting set).

1. Candidate optimizers were found with a floating-point MILP (HiGHS via
   `scipy.optimize.milp`, `milp_table.py`). **The MILP is not part of the
   exactness claim.**
2. Optimality of each candidate is certified by `exact_bb.c`, a
   branch-and-bound in exact integer arithmetic: weights are scaled by
   L = lcm(1,…,N) (298 bits at N=200) and held as checked 512-bit integers,
   branching deletes one element of an uncovered forbidden set, and pruning
   uses a packing lower bound (pairwise-disjoint uncovered forbidden sets
   each force a deletion of at least their minimum weight). Node counts are
   in `certify200.log` (31,377,616 nodes in total over the 400 rows).

## Reproduce

```sh
bash run_all.sh        # verifier + exact certification of all rows
python3 verify.py      # admissibility, exact values, anchors, brute force N<=20, mutations
```

## Authorship / AI disclosure

David Balsa <davidbp87@gmail.com>. This work was produced with AI assistance
(Muse Spark 1.3, including adversarial self-review); David authorized the work
and its publication but did not personally check the mathematics. It is not
human peer review.
