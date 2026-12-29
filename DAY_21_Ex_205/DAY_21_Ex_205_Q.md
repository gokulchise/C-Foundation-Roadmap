Exercise 205 — Injected Clock and Deterministic Rate Limiting

Objective: 
	Implement a logging rate limiter that permits a message once every 100 ms without blocking.


typedef uint32_t (*Clock)(void *);


Explanation: 
	Inject a controllable clock instead of reading the hardware timer directly. This makes timing boundaries and rollover behavior independently testable.