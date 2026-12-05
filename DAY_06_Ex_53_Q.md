Day 6 — Exercise 53: String Command Comparison

Concepts: Strings, pointers, character comparison and UART command processing.

1. Objective
Write a C program to compare a received UART command with predefined commands and identify the corresponding operation without using strcmp().

2. Input
char rx_command[] = "MOTOR_START";

Supported commands:
Command	        Operation	        Command ID
MOTOR_START	    Start motor	            1
MOTOR_STOP	    Stop motor	            2
GET_STATUS	    Read motor status	    3
CLEAR_FAULT	    Clear motor fault	    4
Other commands	Invalid command	        0

3. Programming requirements
- Implement the following two functions:
uint8_t CompareStrings(const char *str1,
                       const char *str2);

uint8_t IdentifyCommand(const char *command);

Function	        Purpose
CompareStrings()	Return 1 if both strings match exactly; otherwise return 0
IdentifyCommand()	Return the corresponding command ID

Conditions:
- Do not use strcmp(), strncmp() or strlen().
- Use pointers and loops for comparison.
- Perform case-sensitive comparison.
- Reject partial command matches.
- Return zero for NULL pointers.
- Assume valid input strings are null-terminated.

Exact string comparison:
Compare with MOTOR_START:
'M' 'O' 'T' 'O' 'R' '_' 'S' 'T' 'A' 'R' 'T' 
-> Match = Return 1. 

Compare with MOTOR_START:
'M' 'O' 'T' 'O' 'R' '_' 'S' 'T' 'O' 'P' '\0'
-> Mismatch = Return 0 

4. Expected output

Received Command : MOTOR_START
Command ID       : 1
Command Status   : VALID
Operation        : Start Motor

- For an unsupported command:

Received Command : MOTOR_RUN
Command ID       : 0
Command Status   : INVALID
Operation        : No Action


5. Boundary test cases
Received command	Command ID	    Status
"MOTOR_START"	        1	        Valid
"MOTOR_STOP"	        2	        Valid
"GET_STATUS"	        3	        Valid
"CLEAR_FAULT"	        4	        Valid
"MOTOR"	                0	        Invalid
"motor_start"	        0	        Invalid
"MOTOR_START123"	    0	        Invalid
""	                    0	        Invalid
NULL	                0	        Invalid

6. Hints
- Compare individual characters:
if (*str1 != *str2)
{
    return 0U;
}

- Move to the next character:
str1++;
str2++;

- Verify that both strings end together:
(*str1 == '\0') && (*str2 == '\0')

- Identify the command:
if (CompareStrings(command, "MOTOR_START") == 1U)
{
    return 1U;
}

Target complexity: 
    O(n) time and O(1) auxiliary space per string comparison.

Practical application: 
    UART command parsing, AT command processing, industrial motor control and communication protocol development.

Note: 
    For actual UART receive buffers, validate null termination using Exercise 51 before performing string comparison.

5. Key takeaways
Concept	            Explanation
*str1 != *str2	    Character mismatch detection
str1++	            Move to the next character
'\0'	            End-of-string detection
switch-case	        Command dispatch
Time complexity	    O(n) per comparison
Auxiliary space	    O(1)

Remember: 
    Always validate UART buffer null termination before comparing strings.

This program simulates command processing using printf(); it does not directly control motor hardware. Expected results are logically verified, not compiler-tested.


Your task: 
    Write the complete C program implementing both functions.
