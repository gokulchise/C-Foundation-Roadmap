Exercise 200 — Recording Test Doubles and Call Ordering

Objective: 
	Verify that peripheral initialization operations execute in the correct order.


	RESET	-> 	CONFIGURE 	-> 	ENABLE 
Stop the initialization sequence immediately when any operation fails.

Explanation: 
	A recording test double captures the operation sequence and injects errors at selected steps.