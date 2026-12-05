Day 6 — Exercise 51: Bounded String Length

Concepts: Strings, pointers, NULL termination, buffer boundaries and memory safety.

1. Objective
Write a C program to calculate the length of a string without reading beyond the specified buffer size.

2. Input
char rx_buffer[] = "MOTOR_START";

uint16_t max_length = sizeof(rx_buffer);

- String memory representation:
    [0] [1] [2] [3] [4] [5] [6] [7] [8] [9] [10] [11]
    'M' 'O' 'T' 'O' 'R' '_' 'S' 'T' 'A' 'R' 'T'  '\0'
    
    - String length = 11 characters 
    - Buffer size (including '\0') = 12 bytes 
    
3. Programming requirements
- Implement the following two functions:
uint16_t BoundedStringLength(const char *str,
                             uint16_t max_length);

uint8_t IsNullTerminated(const char *str,
                         uint16_t max_length);
                         
Function	            Purpose
BoundedStringLength()	Calculate string length within the buffer limit
IsNullTerminated()	    Check whether '\0' exists within the buffer

Conditions:
- Do not use strlen() or strnlen().
- Use pointers and loops.
- Stop when '\0' is encountered or the maximum length is reached.
- Handle NULL pointers and zero-length buffers by returning zero.
- Do not modify the original string or read beyond the supplied buffer size.

4. Expected output                         

Received String     : MOTOR_START
Buffer Size         : 12
String Length       : 11
Null Terminated     : YES

For a buffer without NULL termination:
char rx_buffer[5] = {'S', 'T', 'A', 'R', 'T'};

Buffer Size         : 5
String Length       : 5
Null Terminated     : NO

5. Boundary test cases

Input	    Max length	String length	Null terminated
"HELLO"	        6	        5	            Yes
""	            1	        0	            Yes
"A"	            2	        1	            Yes
{'A','B','C'}	3	        3	            No
NULL	        5	        0	            No

6. Hints
- Check the buffer boundary before dereferencing the pointer.
while ((length < max_length) && (*str != '\0'))
{
    length++;
    str++;
}

- After validating the input pointer, NULL termination can be determined using:
length < max_length

Target complexity: 
    O(n) time and O(1) auxiliary space.

Practical application: 
    UART receive buffers, AT command processing, serial command parsing and embedded communication protocols.

Important: Do not print a non-terminated buffer using an unrestricted %s format specifier. The caller must also ensure that max_length does not exceed the accessible buffer size.

7. Key takeaways

Concept	                    Explanation
'\0'	                    String termination character
NULL	                    Null pointer
sizeof()	                Array size in bytes, when applied to the actual array
Short-circuit evaluation	Prevents unnecessary dereferencing
Time complexity	            O(n)
Auxiliary space	            O(1)

Your task: 
    Write the complete C program implementing both functions.
