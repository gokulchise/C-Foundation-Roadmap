Exercise 211 — Fault Injection and Cleanup-Path Testing

Objective: 
	Inject failures at every resource initialization stage and verify that all acquired resources are released.


Injected failure	Resources released	Remaining resources
No failure					3					0
Stage 0						0					0
Stage 1						1					0
Stage 2						2					0

Explanation: 
	Simulate failures systematically rather than relying only on normal execution tests.