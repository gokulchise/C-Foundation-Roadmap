Day 5 — Exercise 39: Peripheral Status Register and Fault Management

In Exercise 39, you will learn how embedded firmware monitors peripheral status, detects multiple faults, prioritizes critical errors, and acknowledges hardware events.

1. Learning objectives
By completing this exercise, you will understand:
- Status registers versus configuration registers.
- Individual and combined bit masks.
- ANY and ALL flag detection.
- Fault detection and prioritization.
- Event acknowledgment.
- Write-one-to-clear (W1C) register behavior.
- Peripheral fault-management API design.
- Defensive programming and boundary-condition testing.

2. Theory — What is a status register?
A status register contains information about the current operating condition of a hardware peripheral.

Unlike a configuration register, which primarily controls how a peripheral operates, a status register primarily reports what is happening inside the peripheral.

- Configuration register	                    Status register
Controls peripheral operation	            Reports peripheral conditions
Usually configured by firmware	            Often updated by hardware
Operating mode	                            Busy or ready
Communication speed	                        Transmission completed
Peripheral enable	                        Data available
Interrupt enable	                        Interrupt pending
Output configuration	                    Fault detected

Practical embedded examples:
- Peripheral	    Typical status flags
UART	            RX ready, TX complete, overrun error
SPI	                Busy, receive buffer ready, mode fault
ADC	                Conversion complete, overrun
I2C	                Bus busy, NACK, arbitration lost
Motor driver	    Overcurrent, overtemperature, undervoltage
Timer	            Overflow, capture event, compare match
DMA	                Transfer complete, transfer error

For example, in a motor-control application, firmware may need to detect overcurrent and overtemperature simultaneously before deciding whether to stop the motor.

3. Exercise problem statement
Develop a simulated Motor Driver Peripheral Status Register and Fault Management System using an 8-bit register.
    uint8_t statusReg = 0x00U;
This is a fictional hardware register designed for learning, not the actual register layout of a specific motor driver.

Register architecture:
MOTOR_STATUS_REGISTER:
B7      B6      B5      B4      B3      B2      B1      B0 
0       0       0       0       0       0       0       0 
RSV     UV      OT      OC      ERR     DONE    BUSY    RDY 

Bit	Flag	        Mask	Description
0	READY	        0x01	Peripheral ready
1	BUSY	        0x02	Peripheral operating
2	COMPLETE	    0x04	Operation completed
3	COMM_ERROR	    0x08	Communication error
4	OVERCURRENT	    0x10	Excessive motor current
5	OVERTEMP	    0x20	Excessive temperature
6	UNDERVOLTAGE	0x40	Insufficient supply voltage
7	RESERVED	    0x80	Must not be modified

For this simulation, READY and BUSY represent operating conditions. COMPLETE and the four fault flags represent latched events that can be acknowledged.

4. Concept 1 — Individual bit masks
In previous exercises, you passed the bit position to your functions.

In this exercise, you will primarily pass bit masks.
#define STATUS_READY          (1U << 0)
#define STATUS_BUSY           (1U << 1)
#define STATUS_COMPLETE       (1U << 2)
#define STATUS_COMM_ERROR     (1U << 3)
#define STATUS_OVERCURRENT    (1U << 4)
#define STATUS_OVERTEMP       (1U << 5)
#define STATUS_UNDERVOLTAGE   (1U << 6)
#define STATUS_RESERVED       (1U << 7)

Bit position versus bit mask
Property	                    Bit position	                Bit mask
Example	                            4	                        0x10
Represents	                    Bit index	                    Selected bits
Multiple bits simultaneously	    No	                        Yes
Typical usage	                Individual bit manipulation	    Status and fault management

The advantage of a mask-based API is that you can manipulate multiple flags using a single function call.

5. Concept 2 — Combined bit masks
Suppose you want to monitor both overcurrent and overtemperature.
    uint8_t faultMask = STATUS_OVERCURRENT |
                    STATUS_OVERTEMP;

- OVERCURRENT   - 0X10 => 0 0 0 1 0 0 0 0 
                                        OR
- OVERTEMP      - 0X20 => 0 0 1 0 0 0 0 0 
_________________________________________
Combined mask   - 0X30 => 0 0 1 1 0 0 0 0 

Create the following combined masks in your program:
Combined mask	                Flags included	                        Expected HEX
STATUS_OPERATING_MASK	        READY, BUSY	                            0x03
STATUS_CRITICAL_FAULT_MASK	    OVERCURRENT, OVERTEMP, UNDERVOLTAGE	    0x70
STATUS_ALL_FAULT_MASK	        COMM_ERROR and all critical faults	    0x78
STATUS_ACK_MASK	                COMPLETE and all faults	                0x7C
STATUS_VALID_MASK	            All non-reserved flags	                0x7F

Use the individual flag macros and bitwise OR to generate these combined masks rather than hardcoding their hexadecimal values.

6. Concept 3 — ANY versus ALL flag detection
This is one of the most important concepts in this exercise.

ANY flag detection
Check whether at least one requested flag is active.
if ((statusReg & faultMask) != 0U) {
    // At least one requested fault is active.
}

ALL flag detection
Check whether every requested flag is active.
if ((statusReg & faultMask) == faultMask) {
    // Every requested fault is active.
}

7. Concept 4 — Fault prioritization
Multiple faults can occur simultaneously in an embedded system.

For example:
    statusReg = 0x78U;

This means all four fault flags are active.

- Define an enumeration:
typedef enum {
    FAULT_NONE = 0,
    FAULT_OVERCURRENT,
    FAULT_OVERTEMP,
    FAULT_UNDERVOLTAGE,
    FAULT_COMMUNICATION
} eFaultType;

Your function should return the highest-priority active fault without modifying the register.
Status register	        Active faults	                Expected return
0x00	                None	                        FAULT_NONE
0x08	                Communication	                FAULT_COMMUNICATION
0x60	                Temperature, undervoltage	    FAULT_OVERTEMP
0x70	                All critical faults	            FAULT_OVERCURRENT
0x78	                All faults	                    FAULT_OVERCURRENT
0x03	                No faults	                    FAULT_NONE

Note: This priority order is defined for the exercise. Actual fault priorities and safety responses must be based on the hardware and system safety requirements.


8. Concept 5 — Write-one-to-clear (W1C)
This is a particularly important concept for embedded firmware engineers.

Some hardware status registers use a special access mechanism called Write-One-to-Clear.

In a W1C field:
- Writing 1 clears the corresponding flag.
- Writing 0 leaves the corresponding flag unchanged.

Normal register versus W1C register
Written bit	        Normal R/W register	        W1C register
0	                Sets bit to 0	            Leaves bit unchanged
1	                Sets bit to 1	            Clears bit to 0

Suppose a hardware status register contains:
    STATUS_REG = 0x34;

The active flags are COMPLETE, OVERCURRENT and OVERTEMP.

You want to acknowledge only COMPLETE.
For a suitable hardware W1C register, the firmware writes:
    STATUS_REG = STATUS_COMPLETE;

- How to simulate W1C in C
Your "statusReg" is an ordinary RAM variable. It does not have automatic hardware W1C behavior.

Therefore, your acknowledgment function must simulate that behavior using bitwise clearing.

Important: Do not confuse the simulated implementation with the actual hardware register write operation.
Environment	Operation
Simulated RAM variable	reg &= ~mask;
Suitable hardware W1C register	STATUS_REG = mask;

Avoid blindly using read-modify-write operations on real W1C registers, because doing so may unintentionally acknowledge unrelated active flags. Always check the peripheral reference manual, especially for registers containing mixed access types.

Acknowledging a fault flag also does not necessarily resolve the underlying physical fault.

9. Programming requirements
- Function 1 — Set status flags
eStatusResult Status_SetFlags(
    uint8_t *reg,
    uint8_t mask
);

Purpose: Simulate hardware setting one or more status flags.

Requirements: validate the pointer and mask, set the requested flags, preserve unrelated flags, and return an appropriate status code.

Example:
statusReg = 0x01U;

Status_SetFlags(
    &statusReg,
    STATUS_OVERCURRENT | STATUS_OVERTEMP
);

Expected register: 0x31.

- Function 2 — Clear status flags
eStatusResult Status_ClearFlags(
    uint8_t *reg,
    uint8_t mask
);

Purpose: Simulate hardware clearing one or more status flags.

Example:
statusReg = 0x33U;
Status_ClearFlags(&statusReg, STATUS_BUSY);

Expected register: 0x31.

This function represents simulated hardware-side behavior, not necessarily an operation that firmware can perform on a real status register.

- Function 3 — Check ANY flags
eStatusResult Status_CheckAny(
    const uint8_t *reg,
    uint8_t mask,
    bool *isActive
);

Requirements: return true through the output pointer if at least one requested flag is active. Otherwise, return "false". Do not modify the register.

-Function 4 — Check ALL flags
eStatusResult Status_CheckAll(
    const uint8_t *reg,
    uint8_t mask,
    bool *isActive
);

Requirements: return "true" through the output pointer only when every requested flag is active. Do not modify the register.

For both functions, include:
#include <stdbool.h>

- Function 5 — Get highest-priority fault
eStatusResult Status_GetHighestFault(
    const uint8_t *reg,
    eFaultType *fault
);

Requirements: validate both pointers, check the fault flags according to the defined priority, return the highest-priority fault through the output pointer, and preserve the register.

- Function 6 — Acknowledge status flags
eStatusResult Status_AcknowledgeFlags(
    uint8_t *reg,
    uint8_t mask
);


Purpose: Simulate firmware acknowledging W1C events.

Only the following flags can be acknowledged:
Flag	        Acknowledgment allowed
READY	            No
BUSY	            No
COMPLETE	        Yes
COMM_ERROR	        Yes
OVERCURRENT	        Yes
OVERTEMP	        Yes
UNDERVOLTAGE	    Yes
RESERVED	        No

If a mask contains even one non-acknowledgeable flag, reject the entire operation without modifying the register.

- Function 7 — Convert fault to text
    const char *Status_GetFaultText(eFaultType fault);

Expected return strings:
Input	                    Return string
FAULT_NONE	                "NO FAULT"
FAULT_OVERCURRENT	        "OVERCURRENT"
FAULT_OVERTEMP	            "OVERTEMPERATURE"
FAULT_UNDERVOLTAGE	        "UNDERVOLTAGE"
FAULT_COMMUNICATION	        "COMMUNICATION ERROR"
Invalid enum value	        "UNKNOWN FAULT"

You can use a switch statement for this function.

10. Parameter validation requirements
Define the following status enumeration:
typedef enum {
    STATUS_OK = 0,
    STATUS_INVALID_PARAM,
    STATUS_INVALID_MASK
} eStatusResult;

Apply the following validation rules.
Condition	                            Expected result
NULL register pointer	                STATUS_INVALID_PARAM
NULL output pointer	                    STATUS_INVALID_PARAM
Mask equals zero	                    STATUS_INVALID_MASK
Mask contains reserved bit	            STATUS_INVALID_MASK
Acknowledge mask contains READY	        STATUS_INVALID_MASK
Acknowledge mask contains BUSY	        STATUS_INVALID_MASK
Valid operation	                        STATUS_OK

On failure, the register and any output variables must remain unchanged.

If multiple validation failures exist, check pointers before checking masks.

11. Application implementation — main()
Initialize the register:
    uint8_t statusReg = 0x00U;

Perform the following operations sequentially.
Step	    Operation	                        Expected register
1	        Initialize register	                        0x00
2	        Set READY	                                0x01
3	        Set BUSY	                                0x03
4	        Clear BUSY	                                0x01
5	        Set COMPLETE	                            0x05
6	        Set OVERCURRENT and OVERTEMP	            0x35
7	        Check ANY critical faults	                0x35
8	        Check ALL critical faults	                0x35
9	        Get highest-priority fault	                0x35
10	        Acknowledge COMPLETE	                    0x31
11	        Acknowledge OVERCURRENT	                    0x21
12	        Get highest-priority fault	                0x21
13	        Set UNDERVOLTAGE and COMM_ERROR	            0x69
14	        Get highest-priority fault	                0x69
15	        Acknowledge all fault flags	                0x01
16	        Check ANY fault flags	                    0x01
17	        Get highest-priority fault	                0x01

12. Expected program output
========================================================
       MOTOR DRIVER STATUS AND FAULT MANAGEMENT
========================================================

Operation                         HEX      BINARY
--------------------------------------------------------
Initial Register                  0x00     00000000
Set READY                         0x01     00000001
Set BUSY                          0x03     00000011
Clear BUSY                        0x01     00000001
Set COMPLETE                      0x05     00000101
Set OC and OT                     0x35     00110101

ANY critical fault active         : TRUE
ALL critical faults active        : FALSE
Highest priority fault            : OVERCURRENT

Acknowledge COMPLETE              0x31     00110001
Acknowledge OVERCURRENT           0x21     00100001

Highest priority fault            : OVERTEMPERATURE

Set UV and COMM_ERROR             0x69     01101001

Highest priority fault            : OVERTEMPERATURE

Acknowledge all faults            0x01     00000001

ANY fault active                  : FALSE
Highest priority fault            : NO FAULT

--------------------------------------------------------
Final Register                    0x01     00000001
========================================================


13. Mandatory boundary-condition testing
After implementing the normal application sequence, test the following cases independently.

Assume the initial register is 0x35 unless otherwise specified.
Test case	                        Expected result	    Final register
SET with NULL pointer	            INVALID_PARAM	        —
SET with zero mask	                INVALID_MASK	        0x35
SET reserved bit	                INVALID_MASK	        0x35
CLEAR with reserved bit	            INVALID_MASK	        0x35
Check ANY with NULL output	        INVALID_PARAM	        0x35
Check ALL with zero mask	        INVALID_MASK	        0x35
Acknowledge READY	                INVALID_MASK	        0x35
Acknowledge BUSY	                INVALID_MASK	        0x35
Acknowledge READY and COMPLETE	    INVALID_MASK	        0x35
Acknowledge inactive COMM_ERROR	    OK	                    0x35
Acknowledge all faults	            OK	                    0x05
Get fault with NULL output	        INVALID_PARAM	        0x35
Get fault from 0x00	                OK, FAULT_NONE	        0x00
Get fault from 0x78	                OK, FAULT_OVERCURRENT	0x78
SET READY when register is 0x80	    OK	                    0x81

The last test verifies that an existing reserved bit is preserved even when valid flags are modified.

Also verify that output variables remain unchanged when a GET or CHECK function returns an error.


14. Programming hints
These are hints only, not the complete solution.

Hint 1 — Setting multiple flags
Use the bitwise OR operator.
    reg | mask

Hint 2 — Clearing multiple flags
Use bitwise AND with an inverted mask.
    reg & ~mask

Hint 3 — Detecting an unsupported mask
To identify whether a mask contains any bits outside an allowed mask:
    (mask & ~allowedMask) != 0U
Think about how you can use this expression for both general mask validation and W1C acknowledgment validation.

Hint 4 — Zero-mask validation
The ALL expression has an interesting edge case:
    (statusReg & 0U) == 0U
This always evaluates to true.

That is why your API must reject zero masks before checking flags.

Hint 5 — Fault prioritization
Consider using an ordered sequence of if and else if conditions.
Check the highest-priority fault first.

Hint 6 — Guard clauses
Instead of deeply nested if-else blocks, try validating parameters and returning immediately when an error occurs.
This will help improve upon your Exercise 38 implementation.

Hint 7 — Portable output
Reuse your binary-printing function from Exercise 37 rather than using %08b.

Compile your program with:
    gcc -std=c11 -Wall -Wextra -Wpedantic exercise39.c -o exercise39
Aim for zero compiler warnings.
