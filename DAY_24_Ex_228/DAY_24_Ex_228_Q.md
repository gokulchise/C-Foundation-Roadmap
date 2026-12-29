Exercise 228 — Absolute and Relative Comparison of Sensor Values

Objective: 
	Compare floating-point measurements using configurable tolerances.
		|a - b| <= max(ϵabs, ϵrel max(|a|, |b|))


- Measurement A			=> 1000
- Measurement B 		=> 1000.1
- Relative tolerance	=> 0.001
- Absolute difference	=> 0.1
- Allowed difference	=> 1.0001

	-> Approximately equal
Illustrative comparison using a fixed absolute tolerance of 10⁻⁹.

Actual program verification: 
	Absolute, relative, extreme-value and invalid-input checks passed.