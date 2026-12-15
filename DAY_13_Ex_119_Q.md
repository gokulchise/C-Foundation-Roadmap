Exercise 119: Automatic and Static Storage Duration

Concepts: Automatic variables, static local variables, storage duration, persistent state and initialization.

1. Objective
Write a C program to demonstrate the difference between automatic and static local variables by implementing function counters and a persistent event counter with reset functionality.

2. Input
uint32_t number_of_calls = 5U;

- Declare the following variables inside their respective functions:
uint32_t automatic_count = 0U;

static uint32_t static_count = 0U;

3. Programming requirements
- Implement the following functions:
uint32_t Counter_Automatic(void);

uint32_t Counter_Static(void);

uint32_t Counter_Event(bool reset);

Conditions:
- Initialize the automatic counter to zero on every function call.
- Retain the static counter value between function calls.
- Increment each counter when its function is called.
- Reset the event counter when reset is true.
- Prevent static counters from wrapping around at UINT32_MAX by using saturation.
- Do not use global counter variables.
- Do not use dynamic memory allocation.

4. Automatic vs. static counter

    Counter values across five consecutive function calls:

                    Call 1      Call 2      Call 3      Call 4      Call 5 
    Auto counter    1           1           1           1           1 
                                Reinitialized every call 

    Static counter  1           2           3           4           5 
                                Retains previous value 

5. Expected output
            --- Automatic and Static Storage Duration ---

Call    Automatic Counter    Static Counter
1       1                    1
2       1                    2
3       1                    3
4       1                    4
5       1                    5

--- Persistent Event Counter ---

Event 1      : 1
Event 2      : 2
Event 3      : 3
Reset        : 0
Event 4      : 1
Event 5      : 2

--- Verification ---

Automatic Counter Test : PASSED
Static Counter Test    : PASSED
Event Counter Test     : PASSED
Counter Reset Test     : PASSED

Storage Duration Status: COMPLETED

6. Test cases
Operation	                                Expected result
Automatic counter called five times	        1, 1, 1, 1, 1
Static counter called five times	        1, 2, 3, 4, 5
Event counter called three times	        1, 2, 3
Reset event counter	                        0
Event after reset	                        1
Reset repeatedly	                        0
Counter at UINT32_MAX	                    Remains UINT32_MAX

7. Hints
- Automatic variable:
uint32_t count = 0U;

- Static local variable:
static uint32_t count = 0U;

- Saturating increment:
if (count < UINT32_MAX)
{
    count++;
}

- Reset functionality:
if (reset)
{
    count = 0U;
}

8. Practical embedded applications
Application	                Purpose
Fault monitoring	        Maintain fault occurrence counts
Button processing	        Retain previous button state
Digital filters	            Store previous sample values
Software timers	            Maintain elapsed ticks
Communication drivers	    Maintain retry counters
State machines	            Retain internal application state

Time complexity: O(1) per API call.
Auxiliary space: O(1).

Implementation assumption: 
    Single-threaded execution without concurrent interrupt access. Static local variables retain their values throughout program execution, but not across ordinary MCU resets.

Remember: 
    Automatic local variables have a new lifetime for each function invocation. Static local variables have program-long storage duration while retaining local scope.
