# Exercise 213: Metamorphic testing of an array algorithm

Objective: Verify insertion sort using properties: sorted order, permutation preservation, idempotence, and invariance to reversing the original input.

Explanation: Metamorphic relations check how results behave under input transformations without requiring manually calculated outputs for every case.

Build: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror *.c -o exercise`

Actual output:
```text
1000 arrays: ordering, permutation, reversal, idempotence PASS
```
