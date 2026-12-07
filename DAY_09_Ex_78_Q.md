Day 9 — Exercise 78: Button Debouncing

Concepts: GPIO input, switch bouncing, system tick, state management and nonblocking execution.

1. Objective
Write a C program to debounce a mechanical push button using a millisecond system tick without blocking the main program.

The button state must remain unchanged for 20 ms before accepting it as a valid state.

2. Input
#define DEBOUNCE_TIME_MS    (20U)

#define BUTTON_RELEASED     (0U)
#define BUTTON_PRESSED      (1U)

Simulate the following raw button readings:

Time (ms)	Raw button state
0	                0
5	                1
10	                0
15	                1
20	                0
25	                1
35	                1
45	                1
100	                0
105	                1
110	                0
130	                0

3. Visual representation

    - Raw button signal: 
    
           Bounce                                Bounce
    1    ___    ___    _________________________    ___
        |   |  |   |  |                         |  |   |
    0 __|   |__|   |__|                         |__|   |________
                       <------>                         <------->
                        20 ms                             20 ms 


    - Debounced button signal:

                                PRESSED 
    1                          _________________________________
                              |                                 |
    0 ________________________|                                 | RELEASED
      0                25     45               100    110       130

Temporary mechanical bouncing is ignored until the input remains stable for 20 ms.

4. Programming requirements
- Implement the following function:
uint8_t ButtonDebounce(uint8_t raw_state,
                       uint32_t current_tick);

Conditions:
- Initialize the button as released.
- Maintain the previous raw state and stable button state.
- Restart the debounce timer whenever the raw state changes.
- Accept the new state only after 20 ms of stability.
- Handle tick rollover using unsigned subtraction.
- Print messages only when the debounced state changes.
- Do not use HAL_Delay() or blocking wait loops..

5. Expected output
[45 ms] Button PRESSED
[130 ms] Button RELEASED

Total Valid Presses  : 1
Total Valid Releases : 1

Debouncing Status: COMPLETED

6. Hints
- Maintain previous states:
static uint8_t previous_raw_state = BUTTON_RELEASED;
static uint8_t stable_state = BUTTON_RELEASED;

static uint32_t last_change_tick = 0U;

- Detect raw input changes:
if (raw_state != previous_raw_state)
{
    previous_raw_state = raw_state;
    last_change_tick = current_tick;
}

- Check the debounce interval:
if ((uint32_t)(current_tick - last_change_tick)
    >= DEBOUNCE_TIME_MS)
{
    stable_state = raw_state;
}

7. Boundary test cases
Condition	                Expected result
Input stable for 10 ms	    Ignore change
Input stable for 19 ms	    Ignore change
Input stable for 20 ms	    Accept change
Input changes repeatedly	Restart timer
Button remains pressed	    No repeated press event
Timer rollover	            Continue correctly

Time complexity: O(1) per call.
Auxiliary space: O(1).

Practical embedded applications: 
    Push buttons, mechanical switches, keypad inputs, limit switches and control panels.

Remember: 
    Debouncing prevents a single physical button press from being detected as multiple presses.

Your task: 
    Write the complete C program implementing ButtonDebounce().
