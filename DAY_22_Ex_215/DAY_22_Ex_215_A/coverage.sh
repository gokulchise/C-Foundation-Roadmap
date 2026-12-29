#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
cp classify.h classify.c main.c check.h "$tmp/"
cd "$tmp"
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Werror --coverage -O0 -c classify.c main.c
gcc --coverage classify.o main.o -o exercise
./exercise
gcov -b classify.c
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Werror -DMUTANT classify.c main.c -o mutant
if ./mutant; then echo 'Mutant survived (FAIL)'; exit 1; fi
echo 'Boundary mutant detected: PASS'
