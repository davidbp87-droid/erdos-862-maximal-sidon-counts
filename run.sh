#!/bin/sh
set -e
cd "$(dirname "$0")"
sha256sum -c SHA256SUMS
nice -n 10 python3 verify_independent.py
gcc -O3 -o /tmp/count862_test count_maximal_sidon.c
nice -n 10 /tmp/count862_test 45 | grep -q 'maximal=758518'
nice -n 10 /tmp/count862_test 50 | grep -q 'maximal=1922978'
echo "ALL PASS (full table: run count_maximal_sidon.c for each N in data.csv)"
