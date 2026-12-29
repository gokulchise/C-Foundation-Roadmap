Exercise 220 — Loop Optimization and Invariant Calculations

Objective: 
	Move loop-invariant calculations outside a loop and verify equivalent results.

- Original calculation:
for (size_t i = 0; i < n; i++)
    sum += (samples[i] + offset) * gain;


- Alternative calculation:
uint32_t bias = offset * gain;

for (size_t i = 0; i < n; i++)
    sum += samples[i] * gain + bias;


- Actual output:
Sum=150; 100 equivalence cases PASS


Explanation: 
	Loop-invariant calculations can be performed once rather than repeatedly. Whether this improves performance depends on the compiler and target processor.