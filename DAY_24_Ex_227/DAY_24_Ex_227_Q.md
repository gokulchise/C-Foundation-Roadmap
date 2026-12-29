Exercise 227 — Floating-Point Precision and Representable Values

Objective: 
	Understand floating-point representation and why decimal arithmetic can produce unexpected comparison results.

	double a = 0.1;
	double b = 0.2;

	printf("%.17g\n", a + b);
	
	Explanation: 
		Many decimal fractions cannot be represented exactly in binary floating-point formats.