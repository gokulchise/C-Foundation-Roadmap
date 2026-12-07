Day 9 — Exercise 79: Finite State Machine (FSM)

Concepts: Enumerations, switch-case, states, events and state transitions.

1. Objective
Write a C program to implement a motor control Finite State Machine (FSM) that changes its operating state based on received events.

2. Input
- Define system states:
typedef enum
{
    STATE_IDLE,
    STATE_RUNNING,
    STATE_FAULT
} SystemState_t;

- Define system events:
typedef enum
{
    EVENT_START,
    EVENT_STOP,
    EVENT_FAULT,
    EVENT_RESET
} SystemEvent_t;

3. State transition diagram
                            START
                            -----> 
    Initial ------> IDLE    <-----   RUNNING
                    ^ |      STOP       |   
                    | |_                | Fault         
                    |   |Fault          |
                    |   |-->  FAULT <---|
                    |           |
                    |__RESET____|

The system starts in IDLE. A fault stops motor operation, and a RESET event returns the system to IDLE.

4. Programming requirements
- Implement the following functions:
void FSM_ProcessEvent(SystemEvent_t event);
const char *FSM_GetStateName(void);

State transition rules:
Current state	    Event	            Next state
IDLE	            START	            RUNNING
IDLE	            FAULT	            FAULT
RUNNING	            STOP	            IDLE
RUNNING	            FAULT	            FAULT
FAULT	            RESET	            IDLE
Any state	        Unsupported event	Unchanged

Use enum, switch-case and a static state variable. Do not use blocking delays or dynamic memory allocation.

5. Test sequence

SystemEvent_t events[] = {
    EVENT_START,
    EVENT_STOP,
    EVENT_START,
    EVENT_FAULT,
    EVENT_START,
    EVENT_RESET,
    EVENT_START,
    EVENT_STOP
};

6. Expected output

Initial State : IDLE

START : IDLE    -> RUNNING
STOP  : RUNNING -> IDLE
START : IDLE    -> RUNNING
FAULT : RUNNING -> FAULT
START : FAULT   -> FAULT
RESET : FAULT   -> IDLE
START : IDLE    -> RUNNING
STOP  : RUNNING -> IDLE

Final State : IDLE

FSM Status: COMPLETED

7. Hints
- Maintain the current state:
static SystemState_t current_state = STATE_IDLE;

- Process events based on the current state:
switch (current_state)
{
    case STATE_IDLE:
        if (event == EVENT_START)
        {
            current_state = STATE_RUNNING;
        }
        break;

    // Implement remaining transition rules 
}

Time complexity: O(1) per event.
Auxiliary space: O(1).

Practical embedded applications: 
    Motor control, communication protocols, industrial automation, battery management and device operating modes.

Remember: 
    The next state depends on both the current state and the received event. [Current State + Event -> Next State]

This exercise simulates motor-control states only; actual motor protection requires additional hardware and firmware safety mechanisms.
