Day 10 — Exercise 91: Fault Latch and Explicit Recovery

Concepts: Fault handling, state retention, structures, safety logic and manual recovery.

1. Objective
Write a C program to implement a fault-latching mechanism for a motor controller.

When a fault occurs, disable the motor and latch the fault. The motor must remain disabled even after the fault disappears, until an explicit reset is requested under fault-free conditions.

2. Input
#define MOTOR_ENABLED     (1U)
#define MOTOR_DISABLED    (0U)

#define FAULT_ACTIVE      (1U)
#define FAULT_INACTIVE    (0U)

typedef struct
{
    uint8_t fault_active;
    uint8_t fault_latched;
    uint8_t motor_state;

} FaultController_t;

Simulate the following sequence:
Step	Fault input	    Reset request
1	    Inactive	    No
2	    Active	        No
3	    Active	        Yes
4	    Inactive	    No
5	    Inactive	    Yes
6	    Active	        No
7	    Inactive	    Yes

3. Fault-latching mechanism

                        NORMAL STATE (Motor Enabled)
                            |           ^
                            |           |
                Fault       |           |   Fault cleared + Explicit reset 
                detected    |           |
                            |           |
                            |           |
                        FAULT LATCHED (Motor Disabled)
                Fault disappearance alone does not clear the latch.

4. Programming requirements
- Implement the following functions:
void Fault_Init(FaultController_t *controller);

void Fault_Update(FaultController_t *controller,
                  uint8_t fault_active);

uint8_t Fault_Reset(FaultController_t *controller);

uint8_t Fault_GetMotorState(
    const FaultController_t *controller);

Conditions:
- Initialize the simulated motor to ENABLED with no fault.
- Disable the motor immediately when a fault occurs.
- Retain the fault latch even after the fault disappears.
- Reject reset requests while the fault is active.
- Clear the latch and enable the simulated motor after a successful reset.
- Return 1U for reset success and 0U for failure.
- Validate NULL pointers; return MOTOR_DISABLED for an invalid motor-state query.
- Count fault-latching events and successful and rejected resets.
- Do not use dynamic memory allocation.

5. Expected output

Step 1: Fault INACTIVE | Latch: 0 | Motor: ENABLED
Step 2: Fault ACTIVE   | Latch: 1 | Motor: DISABLED
Step 3: Reset REJECTED | Latch: 1 | Motor: DISABLED
Step 4: Fault INACTIVE | Latch: 1 | Motor: DISABLED
Step 5: Reset SUCCESS  | Latch: 0 | Motor: ENABLED
Step 6: Fault ACTIVE   | Latch: 1 | Motor: DISABLED
Step 7: Reset SUCCESS  | Latch: 0 | Motor: ENABLED

Total Fault Events : 2
Successful Resets  : 2
Rejected Resets    : 1

Final Motor State: ENABLED

Fault Controller Status: COMPLETED

6. Hints
- Latch the fault:
controller->fault_active = fault_active;

if (fault_active != FAULT_INACTIVE)
{
    controller->fault_latched = 1U;
    controller->motor_state = MOTOR_DISABLED;
}

- Reject recovery while a fault exists:
if ((controller == NULL) ||
    (controller->fault_active != FAULT_INACTIVE))
{
    return 0U;
}

- Perform explicit recovery:
controller->fault_latched = 0U;
controller->motor_state = MOTOR_ENABLED;

return 1U;

7. Test cases
Condition	                        Expected motor state
No fault	                        ENABLED
Fault detected	                    DISABLED
Fault remains active	            DISABLED
Fault disappears without reset	    DISABLED
Reset during active fault	        DISABLED
Reset after fault disappears	    ENABLED
New fault after recovery	        DISABLED

Time complexity: O(1) per operation.
Auxiliary space: O(1).

Practical embedded applications: 
    IGBT fault handling, motor controllers, overcurrent protection, thermal protection and industrial automation.

Remember: 
    Fault disappearance and fault recovery are two different conditions.

Implementation assumption: 
    Automatic motor enabling after a successful reset is used only for this simulation. 
    Real industrial equipment may require a separate start command, hardware interlocks and additional safety checks to prevent unexpected motor restart.
