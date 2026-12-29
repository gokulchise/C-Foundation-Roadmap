Exercise 214 — Reproducible Fuzz Testing of a Bounded Parser

Objective: 
	Test a binary packet parser using deterministic pseudorandom inputs and an independent reference validator.


uint32_t seed = UINT32_C(0xC0FFEE);


- Fuzz testing results

	20,000 test inputs:-
		- Valid packets accepted	=> 	2,000
		- Invalid packets rejected	=> 	18,000
All results matched the reference validator.

Explanation: 
	A fixed random seed allows a failing input sequence to be reproduced during debugging.