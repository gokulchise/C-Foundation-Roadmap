Exercise 191 — Event Masks and Coalescing Semantics

Objective: 
	Implement a bitmask-based event dispatcher.


#define EV_RX    UINT32_C(1)
#define EV_TIMER UINT32_C(2)
#define EV_FAULT UINT32_C(4)

pending_events |= EV_RX;


Explanation: 
	- Each bit represents a pending event. 
	- Repeated occurrences of the same event are combined rather than counted.