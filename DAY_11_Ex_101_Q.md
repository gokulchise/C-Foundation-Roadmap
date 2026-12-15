Exercise 101: Unsigned Wraparound and Sequence Numbers

Concepts: Unsigned arithmetic, modular arithmetic, counter rollover and sequence number validation.

1. Objective
Write a C program to handle unsigned counter wraparound, calculate elapsed time across timer rollover and validate communication packet sequence numbers.

2. Input
uint8_t counter = 254U;

uint32_t previous_tick = UINT32_MAX - 49U;
uint32_t current_tick = 50U;

uint8_t sequence_numbers[] = {
    253U, 254U, 255U, 0U, 1U, 3U, 4U
};

3. Programming requirements
- Implement the following functions:
uint8_t Counter_Increment(uint8_t counter);

uint32_t Timer_GetElapsed(uint32_t previous_tick,
                          uint32_t current_tick);

uint8_t Sequence_IsValid(uint8_t previous,
                         uint8_t current);


Conditions:
- Increment the counter and handle rollover from 255 to 0.
- Calculate elapsed ticks correctly across UINT32_MAX.
- Validate whether the received sequence number immediately follows the previous sequence number.
- Handle sequence number rollover from 255 to 0.
- Detect missing and duplicate packets.
- After an invalid sequence, use the received sequence number as the new reference for this simulation.
- Do not use signed arithmetic for elapsed tick calculations.

4. Wraparound concept

    - 8-bit unsigned counter:
        253 -> 254 -> 255 --------> 0 -> 1 
                       |_Wraparound_|
        
        (255 + 1) mod 256 = 0;
        - Unsigned wraparound is well-defined in C, including conversion back to an unsigned 8-bit type.

    - 32-bit timer rollover:
        4294967246                      0                   50 
        |___________50 ticks____________|______50 ticks______|
        |____________Total elapsed = 100 ticks_______________|

5. Expected output
--- Unsigned Counter Wraparound ---

Counter: 254
Counter: 255
Counter: 0
Counter: 1
Counter: 2

--- Timer Rollover ---

Previous Tick : 4294967246
Current Tick  : 50
Elapsed Ticks : 100

--- Sequence Number Validation ---

253 -> 254 : VALID
254 -> 255 : VALID
255 -> 0   : VALID
0   -> 1   : VALID
1   -> 3   : INVALID
3   -> 4   : VALID

Valid Sequences   : 5
Invalid Sequences : 1

Unsigned Wraparound Status: COMPLETED

6. Test cases
    Operation	                Input	            Expected result
    Increment	                254	                255
    Increment	                255	                0
    Elapsed ticks	            100 → 150	        50
    Elapsed ticks	            UINT32_MAX → 0	    1
    Elapsed ticks	            500 → 500	        0
    Sequence validation	        255 → 0	            VALID
    Sequence validation	        10 → 12	            INVALID
    Sequence validation	        10 → 10	            INVALID

7. Hints
- Counter increment:
return (uint8_t)(counter + 1U);

- Rollover-safe elapsed time:
return (uint32_t)(current_tick - previous_tick);

- Expected sequence number:
uint8_t expected = (uint8_t)(previous + 1U);

Time complexity: O(1) per operation.
Auxiliary space: O(1).

Practical embedded applications: 
    SysTick counters, nonblocking timers, UART/CAN packet sequence numbers, communication timeout handling and circular buffer indices.

Implementation assumption: 
    The elapsed interval is less than \(2^{32}\) ticks. Sequence validation detects discontinuities but does not independently distinguish packet loss, duplication and out-of-order delivery.

Remember: 
    Unsigned wraparound is not necessarily an error. When used correctly, it is a powerful technique in embedded firmware.
