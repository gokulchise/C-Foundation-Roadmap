Exercise 231 — Q15 Multiplication with Rounding and Saturation

Objective: 
	Perform signed fixed-point multiplication without floating-point arithmetic.
	
int16_t Q15_Mul(int16_t a, int16_t b);

	Actual Value = Q15 integer / 32768;
	

Actual input		Q15 representation
−1.0				−32768
−0.5				−16384
0.0					0
0.5					16384
Maximum positive	32767

- Actual output:
0.5 x 0.5 = 8192/32768
Q15 tests PASS


The resulting Q15 value of 8192 represents 0.25. Multiplication of −1 by −1 saturates to 32767.

Application: 
	Motor control, digital filters and DSP.