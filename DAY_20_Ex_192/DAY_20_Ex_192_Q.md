Exercise 192 — C11 Atomic Event Handoff

Objective: 
	Transfer event flags safely between concurrent execution contexts.


#include <stdatomic.h>

static _Atomic uint32_t pending;


- Producer operation:
atomic_fetch_or_explicit(
    &pending, events, memory_order_release);


- Consumer operation:
uint32_t events = atomic_exchange_explicit(
    &pending, 0U, memory_order_acquire);


Explanation: 
	Atomic operations prevent concurrent modifications from overwriting pending event bits through a non-atomic read-modify-write sequence.