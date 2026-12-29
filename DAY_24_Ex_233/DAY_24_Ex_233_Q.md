Exercise 233 — Signed Piecewise-Linear Interpolation

Objective: 
	Estimate intermediate sensor calibration values using a lookup table.

- Input:
Knot table[] = {
    {0,   -100},
    {100,  100},
    {200, -100}
};


120
						+

60


0				*				*


-60

		+								+
-120	

		0		50		100		150		200	



Explanation: 
	Select the correct segment and calculate the intermediate value using its slope. The implementation supports both increasing and decreasing slopes.

Verification: 
	Signed interpolation, endpoints and extreme 32-bit inputs passed.