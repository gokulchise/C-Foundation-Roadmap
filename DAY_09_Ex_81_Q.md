Day 9 — Exercise 81: UART Line Parser

Concepts: UART reception, character buffers, string processing, command parsing and buffer overflow protection.

1. Objective
Write a C program to receive UART data character by character, assemble complete command strings and execute the corresponding commands when a newline (\n) is received.

2. Input
#define RX_BUFFER_SIZE    (32U)

const char uart_data[] =
    "LED_ON\nLED_OFF\nSTATUS\nUNKNOWN\n";

Command	                    Expected action
LED_ON	                    Turn ON the LED
LED_OFF	                    Turn OFF the LED
STATUS	                    Display current LED status
Any other command	        Display invalid command

Initially, the LED is OFF.

3. Visual representation

    - Incoming UART characters 
    L   E   D   _   O   N   \n 
                |
    Store characters in receive buffer 
                |
    [0]     [1]     [2]     [3]     [4]     [5]     [6] 
    L       E       D       _       O       N       \0
                |
    Newline received -> Process command 

ProcessCommand("LED_ON") -> LED turned ON 
                    |
        Reset buffer index for the next command 

4. Programming requirements
- Implement the following functions:
void UART_ReceiveByte(char received_byte);
void ProcessCommand(const char *command);

Conditions:
- Receive and store one character at a time.
- Use '\n' as the command terminator.
- Ignore carriage return (\r) characters.
- Append '\0' before processing the command.
- Use "strcmp()"" to identify commands.
- Prevent buffer overflow by discarding an oversized command until the next newline.
- Ignore empty commands.
- Do not use dynamic memory allocation.

5. Expected output

Received Command: LED_ON
LED turned ON

Received Command: LED_OFF
LED turned OFF

Received Command: STATUS
LED Status: OFF

Received Command: UNKNOWN
Invalid Command

UART Parser Status: COMPLETED

6. Hints
- Maintain the receive buffer:
static char rx_buffer[RX_BUFFER_SIZE];
static uint16_t rx_index = 0U;
static uint8_t overflow_flag = 0U;

- Detect command completion:
if (received_byte == '\n')
{
    rx_buffer[rx_index] = '\0';

    // Process valid, nonempty command 

    rx_index = 0U;
    overflow_flag = 0U;
}

- Prevent buffer overflow:
if (rx_index < (RX_BUFFER_SIZE - 1U))
{
    rx_buffer[rx_index++] = received_byte;
}
else
{
    overflow_flag = 1U;
}

- Compare commands:
if (strcmp(command, "LED_ON") == 0)
{
    // Turn ON LED 
}

7. Test cases
UART input	                            Expected result
"LED_ON\n"	                            LED ON
"LED_OFF\n"	                            LED OFF
"STATUS\r\n"	                        Display LED status
"UNKNOWN\n"	                            Invalid command
"\n"	                                Ignore
"LED_ON" without newline	            Wait for completion
More than 31 command characters	        Discard oversized command

Time complexity: O(n) per complete command.
Buffer memory: 32 bytes.

Practical embedded applications: 
    UART command interfaces, AT command processing, serial debugging, device configuration and industrial communication.

8. Key takeaways
Parameter	                Description
Receive buffer	            32 bytes
Maximum command length	    31 characters
Command terminator	        \n
String terminator	        \0
Carriage return	            Ignored
Time complexity	            O(n) per command
Buffer space	            O(32) — constant
Dynamic memory allocation	Not required

Remember: 
    Receive → Buffer → Terminate → Parse → Execute → Reset.
