Exercise 188 — Phase-Preserving Periodic Scheduling

Objective: 
	Execute periodic tasks without accumulating timing drift.


uint32_t periods = (now - anchor) / period;

anchor += periods * period;


	0		100		200		300		400
	|--------|-------|-------|---|---|
								 |-----> Poll: 350ms

Even when polling occurs at 350 ms, the next scheduled boundary remains 400 ms.