Exercise 204 — Lifecycle and Reverse-Order Cleanup

Objective: 
	Implement resource initialization and automatic cleanup when an initialization stage fails.


- Pictorial representation:
	
	(i) Initialization sequence: 
			Power 		-> 		Bus 	->  	Sensor 
			
	(ii) Rollback sequence:
			Release bus 	-> 		Release power 