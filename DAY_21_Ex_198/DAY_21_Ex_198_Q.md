Exercise 198 — Opaque Handles and Encapsulated State

Objective: 
	Develop a counter module that hides its internal structure from the application.


typedef struct Counter Counter;

Counter *Counter_Open(void);
bool Counter_Add(Counter *c, uint32_t delta);
bool Counter_Read(const Counter *c, uint32_t *out);
bool Counter_Close(Counter *c);


Explanation: 
	The application accesses an incomplete structure through public APIs. A fixed-capacity memory pool avoids dynamic allocation.