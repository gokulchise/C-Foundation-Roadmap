Exercise 230 — Checked Rounding and Integer Quantization

Objective: 
	Safely convert floating-point measurements into int32_t values.
	
bool Quantize(double value, int32_t *output);


Input			Result
2.5				3
−2.5			−3
2147483647.0	Accepted
2147483647.5	Rejected
NaN				Rejected
Infinity		Rejected

Explanation: 
	Round the input, validate the representable range, and only then perform the integer conversion.

Verification: 
	Signed rounding, overflow rejection and output preservation passed.