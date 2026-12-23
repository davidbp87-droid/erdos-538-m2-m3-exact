#!/usr/bin/env python3
"""Run exact_bb on every row of table200.json; fail if any row is not
certified optimal in exact integer arithmetic."""
import json
import subprocess
import sys


def main():
    table = json.load(open("table200.json"))
    total_nodes = 0
    for r in ("2", "3"):
        for row in table[r]:
            deleted = ",".join(map(str, row["deleted"])) or "-"
            out = subprocess.run(["./exact_bb", r, str(row["N"]), deleted],
                                 capture_output=True, text=True)
            line = out.stdout.strip()
            print(line, flush=True)
            if out.returncode != 0 or not line.startswith("CERTIFIED"):
                print(out.stderr, file=sys.stderr)
                sys.exit(1)
            total_nodes += int(line.rsplit("nodes=", 1)[1])
    print(f"ALL r=2,3 N<=200 CERTIFIED EXACT (total nodes {total_nodes})")


if __name__ == "__main__":
    main()
