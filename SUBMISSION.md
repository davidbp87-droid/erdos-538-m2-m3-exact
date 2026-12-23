# Submission — Erdős #538 (PARTIAL, finite exact values)

**Claim.** Exact values of M₂(N) and M₃(N) for every 1 ≤ N ≤ 200, with
explicit maximizing sets, where M_r(N) is the maximum of Σ_{a∈A} 1/a over
A ⊆ {1,…,N} such that every integer m has at most r representations
m = pa with p prime and a ∈ A. In particular M₂(200) ≈ 5.267376127293 and
M₃(200) ≈ 5.857318327409 (deleted {105,165,195}); M₃(N) = H_N for N ≤ 104.
This extends the exact table previously found in the literature (M₂(N) for
N ≤ 18, July 2026 working report) and agrees with it there. Erdős #538
itself — the best possible upper bound / leading constant — remains open;
this is a finite partial result, not a solution, and no prize is claimed.

**How to check.** Clone the repository and run `bash run_all.sh`: an
independent pure-Python verifier (direct representation counting for all
m ≤ N², exact rational values, anchors at N≤18, brute force for N≤20,
mutation controls) followed by exact integer branch-and-bound certification
of optimality for every row (weights scaled by lcm(1..N) in checked 512-bit
integers; packing lower bound; 31,377,616 nodes in total). Candidate
optimizers came from a floating-point MILP, which plays no role in the
exactness claim. The key lemma — r+1 representations of one m with
a ∈ {1,…,N} force m < N² — is proved in the README.

**Tools / disclosure.** AI-assisted research (Muse Spark 1.3) directed and
authorized by the submitter; adversarial self-review included in the repo
(ADVERSARIAL.md). No independent human verification is claimed.

David Balsa <davidbp87@gmail.com>
