Exercise 187 — Wrap-Safe Elapsed Time and Tick Arithmetic

Objective: 
	Calculate elapsed time correctly when a 32-bit system tick counter rolls over.


uint32_t Elapsed(uint32_t now, uint32_t start)
{
    return now - start;
}

Explanation: 
	Unsigned subtraction automatically handles counter rollover, provided the elapsed duration is shorter than one complete counter revolution.