#!/bin/sh
# Reproduce: independent verifier + exact optimality certification.
set -e
cd "$(dirname "$0")"
python3 verify.py
gcc -O2 -o exact_bb exact_bb.c
python3 certify.py
