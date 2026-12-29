Exercise 235 — Fractional-State Integer Low-Pass Filter

Objective: 
	Implement a first-order integer low-pass filter using fractional internal state.

	y[n] = y[n-1] + x[n] - y[n-1] / 4;
	

120
						(Input = 100)
100 		+		+		+		+		+		+		+		+		+		+
																					* (FilteredOutput = 94)
																			* (FilteredOutput = 92)
90															* (FilteredOutput = 87)
													* (FilteredOutput = 82)
											* (FilteredOutput = 76)
									* (FilteredOutput = 68)
60							
							* (FilteredOutput = 58)
					* (FilteredOutput = 44)

30			
			*  (FilteredOutput = 25)


0	*	(FilteredOutput = 0)

	0		1		2		3		4		5		6		7		8		9		10


	+ -> Input 
	* -> FilteredOutput
	

- Actual output:
Step: 25, 44, 58
Step, convergence and signed input PASS


Explanation: 
	Maintaining Q16 fractional state reduces the truncation errors associated with integer-only filter updates.

Application: 
	ADC filtering, temperature monitoring and current measurement.