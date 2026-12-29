# Exercise 215: Branch coverage and mutation-based test quality

Objective: Test a threshold classifier, measure branch coverage using gcov, then demonstrate that a deliberately changed boundary comparison is caught.

Explanation: Coverage measures executed branches, while mutation testing checks whether tests detect a selected behavioral defect. A single killed mutant does not establish general test completeness.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
All classifier boundaries: PASS
```

Run `sh coverage.sh` to reproduce branch coverage and the deliberate boundary mutant failure.
