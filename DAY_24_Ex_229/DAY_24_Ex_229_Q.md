Exercise 229 — Compensated Summation and Cancellation

Objective: 
	Reduce floating-point rounding errors using Neumaier compensated summation.

Input:
double samples[] = {
    1e16,
    1.0,
    -1e16
};


- Naive summation		=>	0
  Small value lost

- Compensated summation	=>	1
  Correct result in this test


Explanation: 
	Compensation retains rounding-error information that would otherwise be lost when adding numbers with significantly different magnitudes.