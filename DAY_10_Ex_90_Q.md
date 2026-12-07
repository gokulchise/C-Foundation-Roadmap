Day 10 — Exercise 90: Hysteresis Controller

Concepts: Structures, threshold comparison, state retention and actuator control.

1. Objective
Write a C program to control a cooling fan using temperature-based hysteresis.
- Temperature ≥ 35°C → Turn ON the fan.
- Temperature ≤ 30°C → Turn OFF the fan.
- Temperature between 30°C and 35°C → Retain the previous state.
Hysteresis prevents frequent ON/OFF switching when the temperature fluctuates near a threshold.

2. Input
#define FAN_ON_THRESHOLD     (35)
#define FAN_OFF_THRESHOLD    (30)

#define FAN_ON               (1U)
#define FAN_OFF              (0U)

int16_t temperatures[] = {
    25, 30, 33, 35, 37, 34,
    32, 30, 29, 34, 36, 31, 28
};

Initial fan state: OFF.

3. Hysteresis operation

                |         Hysteresis
            ON  |           band
                |         ***<*********
                |         *      |
                |         *      ^
            OFF |********* _______|
                |
                |___________________________
                25 C    30 C    35 C    40 C 
                        Temperature 

    - '*' -> Decreasing temperature 
    - '_' -> Increasing temperature 

- Lower threshold => 30 C [ Fan OFF ]
- Hysteresis width => 5 C [ Retain state ] 
- Upper threshold => 35 C [ Fan ON ]

4. Programming requirements
- Define the controller structure:
typedef struct
{
    int16_t on_threshold;
    int16_t off_threshold;
    uint8_t state;

} Hysteresis_t;

- Implement the following functions:
uint8_t Hysteresis_Init(
    Hysteresis_t *controller,
    int16_t on_threshold,
    int16_t off_threshold);

uint8_t Hysteresis_Update(
    Hysteresis_t *controller,
    int16_t temperature);

uint8_t Hysteresis_GetState(
    const Hysteresis_t *controller);

Conditions:
- Initialize the fan state to OFF.
- Validate NULL pointers.
- Ensure the ON threshold is greater than the OFF threshold.
- Retain the previous state within the hysteresis band.
- Return 1U for successful initialization/update and 0U for failure.
- Return the fan state from Hysteresis_GetState(); return FAN_OFF for a NULL pointer.
- Count the number of ON and OFF transitions.
- Do not use dynamic memory allocation.

5. Expected output

Temperature: 25 C | Fan: OFF
Temperature: 30 C | Fan: OFF
Temperature: 33 C | Fan: OFF
Temperature: 35 C | Fan: ON
Temperature: 37 C | Fan: ON
Temperature: 34 C | Fan: ON
Temperature: 32 C | Fan: ON
Temperature: 30 C | Fan: OFF
Temperature: 29 C | Fan: OFF
Temperature: 34 C | Fan: OFF
Temperature: 36 C | Fan: ON
Temperature: 31 C | Fan: ON
Temperature: 28 C | Fan: OFF

Total ON Transitions  : 2
Total OFF Transitions : 2
Final Fan State       : OFF

Hysteresis Controller Status: COMPLETED

6. Hints
- Implement the hysteresis logic:
if (temperature >= controller->on_threshold)
{
    controller->state = FAN_ON;
}
else if (temperature <= controller->off_threshold)
{
    controller->state = FAN_OFF;
}

No "else" condition is required because the previous state must be preserved within the hysteresis band.

- Validate thresholds:
if (on_threshold <= off_threshold)
{
    return 0U;
}

7. Test cases
Temperature	    Previous state	    Expected state
25°C	            ON	                OFF
30°C	            ON	                OFF
32°C	            OFF	                OFF
32°C	            ON	                ON
34°C	            OFF	                OFF
35°C	            OFF	                ON
40°C	            ON	                ON

Time complexity: O(1) per update.
Auxiliary space: O(1).

Practical embedded applications: 
    Cooling fan control, thermostats, battery charging, motor protection, water-level controllers and voltage monitoring.

Implementation assumption: 
    This exercise uses simulated integer temperature readings and an active-high cooling fan.

Remember: 
    Hysteresis uses two different switching thresholds to prevent unwanted oscillation.
