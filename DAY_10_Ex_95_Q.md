Day 10 — Exercise 95: Integrated UART Command Controller

Concepts: UART parsing, command dispatching, function pointers, state management and fault handling.

1. Objective
Write a C program to control a simulated motor through UART commands using a command lookup table and function pointers.

Integrate command parsing, motor control, fault latching and explicit fault recovery into a single application.

2. Input

#define UART_BUFFER_SIZE    (32U)

#define MOTOR_ON            (1U)
#define MOTOR_OFF           (0U)

#define FAULT_ACTIVE        (1U)
#define FAULT_INACTIVE      (0U)

Supported UART commands:
Command	                Operation
START	                Start motor if no fault exists
STOP	                Stop motor
STATUS	                Display motor and fault status
FAULT	                Simulate fault and stop motor
CLEAR	                Simulate removal of active fault
RESET	                Clear fault latch if fault is inactive
Any other command	    Report unknown command

Simulated UART input:

const char uart_data[] =
    "START\n"
    "STATUS\n"
    "FAULT\n"
    "START\n"
    "RESET\n"
    "CLEAR\n"
    "RESET\n"
    "START\n"
    "STOP\n"
    "HELLO\n"
    "STATUS\n";

3. System architecture

                            UART Received Bytes 
                        S -> T -> A -> R -> T -> \n 
                                    |
                            UART Line Parser 
                        Collect bytes until newline 
                                    |
                            Command Dispatcher 
                        String comparison + Function pointer 
                                    |
            START                  STOP                     STATUS 
            FAULT                  CLEAR                    RESET 
                                    |
                        Motor and Fault Controller 

4. Programming requirements
- Define the controller and command structures:
typedef struct
{
    uint8_t motor_state;
    uint8_t fault_active;
    uint8_t fault_latched;

} Controller_t;

typedef struct
{
    const char *command;
    void (*handler)(Controller_t *controller);

} Command_t;

- Implement the following functions:
void Controller_Init(Controller_t *controller);

void Cmd_Start(Controller_t *controller);
void Cmd_Stop(Controller_t *controller);
void Cmd_Status(Controller_t *controller);
void Cmd_Fault(Controller_t *controller);
void Cmd_Clear(Controller_t *controller);
void Cmd_Reset(Controller_t *controller);

void Command_Execute(Controller_t *controller,
                     const char *command);

void UART_ProcessByte(Controller_t *controller,
                      uint8_t byte);

Conditions:
- Initialize the motor to OFF with no fault.
- Process UART data one byte at a time.
- Execute commands when a newline is received.
- Use strcmp() and a function pointer lookup table.
- Prevent motor starting while a fault is active or latched.
- Reject fault reset while the fault is active.
- Keep the motor OFF after fault reset; require a separate START command.
- Handle buffer overflow by discarding the entire oversized command until the next newline.
- Validate NULL pointers and ignore empty commands.
- Do not use dynamic memory allocation.

5. Expected output

Command: START
Motor Started

Command: STATUS
Motor: ON | Fault: 0 | Latch: 0

Command: FAULT
Fault Detected - Motor Stopped

Command: START
Start Rejected - Fault Present

Command: RESET
Reset Rejected - Fault Active

Command: CLEAR
Active Fault Cleared

Command: RESET
Fault Latch Cleared

Command: START
Motor Started

Command: STOP
Motor Stopped

Command: HELLO
Unknown Command

Command: STATUS
Motor: OFF | Fault: 0 | Latch: 0

Total Recognized Commands : 10
Total Unknown Commands    : 1

UART Command Controller Status: COMPLETED


6. Hints
- Initialize the command lookup table:
static const Command_t commands[] = {
    {"START",  Cmd_Start},
    {"STOP",   Cmd_Stop},
    {"STATUS", Cmd_Status},
    {"FAULT",  Cmd_Fault},
    {"CLEAR",  Cmd_Clear},
    {"RESET",  Cmd_Reset}
};

- Find and execute the command:
if (strcmp(command, commands[i].command) == 0)
{
    commands[i].handler(controller);
    return;
}

- Prevent motor starting during a fault:
if ((controller->fault_active != 0U) ||
    (controller->fault_latched != 0U))
{
    printf("Start Rejected - Fault Present\n");
    return;
}

7. Test cases
Condition	                    Expected result
START without fault	            Motor ON
STOP command	                Motor OFF
FAULT command	                Motor OFF, latch set
START during latched fault	    Rejected
RESET during active fault	    Rejected
CLEAR command	                Active fault cleared, latch retained
RESET after CLEAR	            Latch cleared, motor remains OFF
Unknown command	                Error message
Empty command	                Ignored
Oversized command	            Discarded safely

Time complexity: O(n × m) per command lookup, where n is the number of supported commands and m is the maximum string comparison length.

Auxiliary space: O(1) for the fixed-size UART buffer and controller.

Practical embedded applications: 
    UART debugging consoles, motor controllers, industrial device configuration and diagnostic interfaces.

Remember: 
    A table-driven command dispatcher separates communication parsing from application control logic.

8. Short explanation
Function	            Purpose
Controller_Init()	    Initialize motor and fault variables
UART_ProcessByte()	    Collect UART bytes until newline
Command_Execute()	    Identify and execute commands
Cmd_Start()	            Start motor if no fault exists
Cmd_Stop()	            Stop motor
Cmd_Status()	        Display controller status
Cmd_Fault()	            Latch fault and stop motor
Cmd_Clear() 	        Clear active fault without clearing latch
Cmd_Reset()	            Clear latch after the fault disappears

Implementation assumption: 
    UART communication and motor operation are simulated. 
    The FAULT and CLEAR commands are for testing only; actual hardware fault signals must not be overridden by UART commands.
