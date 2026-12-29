Exercise 209 — Exhaustive Small-Domain Differential Testing

Objective: 
	Verify an unsigned 8-bit saturating addition function against an independent reference implementation.


for (unsigned a = 0; a <= 255U; ++a)
{
    for (unsigned b = 0; b <= 255U; ++b)
    {
        CHECK(sat_add((uint8_t)a, (uint8_t)b) ==
              reference((uint8_t)a, (uint8_t)b));
    }
}


- Values per operand			=> 256
- Total tested combinations		=> 65536