Exercise 222 — Inline Functions and Call-Site Inspection

Objective: 
	Understand how inline functions influence generated machine code.

static inline uint32_t Field(uint32_t reg)
{
    return (reg >> 8U) & UINT32_C(255);
}


- Actual output:
Field=0xAB


Optimization	Observed result
-O0				Function call to Field()
-O2				Function inlined

Explanation: 
	The inline keyword does not guarantee that a function will be inlined. Always inspect generated code when it matters.