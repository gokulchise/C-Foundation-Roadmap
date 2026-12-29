Exercise 201 — Layered Error Translation and Diagnostics

Objective: 
	Translate low-level driver errors into service-level error codes while retaining diagnostic information.

- Driver status		Service status
	BUS_OK			SERVICE_OK
	BUS_TIMEOUT		SERVICE_UNAVAILABLE
	BUS_NACK		SERVICE_UNAVAILABLE

Explanation: 
	Higher layers receive a consistent error interface, while the diagnostic structure records the original failure.