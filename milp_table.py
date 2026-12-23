#!/usr/bin/env python3
"""Candidate optimizers for M_r(N), r=2,3, N<=200, via floating-point MILP
(HiGHS through scipy).  NOT part of the exactness claim: optimality is
certified separately by exact_bb.c in exact integer arithmetic.

Forbidden (r+1)-sets: S such that some m has m/a prime for all a in S.
Any such m satisfies m < N^2 (see exact_bb.c header), so enumerating
m <= N^2 is complete.  The MILP maximises sum x_n/n subject to
sum_{a in S} x_a <= r for every forbidden S.
"""
import json
from fractions import Fraction
from itertools import combinations

import numpy as np
from scipy.optimize import milp, LinearConstraint, Bounds
from scipy.sparse import lil_matrix


def forbidden(N, r):
    bad = set()
    for m in range(2, N * N + 1):
        x, divs, p = m, [], 2
        while p * p <= x:
            if x % p == 0:
                divs.append(p)
                while x % p == 0:
                    x //= p
            p += 1 if p == 2 else 2
        if x > 1:
            divs.append(x)
        reps = sorted(m // p for p in divs if m // p <= N)
        if len(reps) > r:
            bad.update(combinations(reps, r + 1))
    return sorted(bad)


def candidate(N, r):
    bad = forbidden(N, r)
    if not bad:
        return list(range(1, N + 1))
    A = lil_matrix((len(bad), N))
    for i, s in enumerate(bad):
        for a in s:
            A[i, a - 1] = 1
    res = milp(c=-np.array([1.0 / n for n in range(1, N + 1)]),
               constraints=LinearConstraint(A.tocsr(), -np.inf, r),
               bounds=Bounds(0, 1), integrality=np.ones(N),
               options={"mip_rel_gap": 0, "time_limit": 600})
    assert res.x is not None, (r, N, res.message)
    return [i + 1 for i, x in enumerate(res.x) if x > 0.5]


def main():
    table = {}
    for r in (2, 3):
        rows = []
        for N in range(1, 201):
            A = candidate(N, r)
            val = sum(Fraction(1, n) for n in A)
            rows.append({"N": N, "value_num": val.numerator,
                         "value_den": val.denominator,
                         "deleted": [n for n in range(1, N + 1) if n not in A]})
            print(f"r={r} N={N} val={float(val):.12f} deleted={rows[-1]['deleted']}",
                  flush=True)
        table[str(r)] = rows
    with open("table200.json", "w") as f:
        json.dump(table, f, indent=1)
    print("wrote table200.json")


if __name__ == "__main__":
    main()
