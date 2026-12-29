#!/bin/sh
set -eu
cd "$(dirname "$0")"
exe=$(mktemp)
trap 'rm -f "$exe"' EXIT HUP INT TERM
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Werror -DNDEBUG main.c -o "$exe"
"$exe"
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Werror -DNDEBUG -DDEMO_FAILURE main.c -o "$exe"
if "$exe"; then echo 'Intentional failure unexpectedly passed'; exit 1; else rc=$?; fi
[ "$rc" -eq 1 ]
echo 'Intentional failed CHECK rejected with NDEBUG: PASS'
