Exercise 189 — Modular Deadlines and the Half-Range Rule

Objective: 
	Implement deadline comparison that remains correct across tick rollover.


bool Deadline_Reached(uint32_t now,
                      uint32_t deadline)
{
    return (uint32_t)(now - deadline)
           < UINT32_C(0x80000000);
}


Explanation: 
	Modular deadline comparisons require the deadline and observation to remain within the unambiguous half-range of the counter.