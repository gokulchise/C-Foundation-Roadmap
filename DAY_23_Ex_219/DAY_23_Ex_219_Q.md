Exercise 219 — Constant Folding and Dead Branches

Objective: 
	Compare compiler-generated assembly at optimization levels -O0 and -O2.
	
#define DEBUG_ENABLED 0

unsigned Compute(void)
{
    if (DEBUG_ENABLED)
        return 999U;

    return 6U * 7U;
}


- Actual optimized x86-64 assembly:
Compute:
    movl $42, %eax
    ret


- Output:
Constant result=42


Explanation: 
	The compiler calculates constant expressions and eliminates unreachable branches. In this example, constant folding occurred even at -O0.