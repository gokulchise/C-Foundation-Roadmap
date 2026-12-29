Exercise 215 — Branch Coverage and Mutation-Based Test Quality

Objective: 
	Measure test coverage and demonstrate that the tests can detect a deliberately introduced programming defect.


- Correct implementation:
if (value > 100)
    return HIGH;


- Deliberately defective implementation:
if (value >= 100)
    return HIGH;


The test case containing exactly 100 must detect the defective comparison.

- Classifier line coverage
	100%
	4/4 executable lines

- Classifier branch coverage
	100%
	4/4 branch outcomes taken