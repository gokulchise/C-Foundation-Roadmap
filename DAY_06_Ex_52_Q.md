Day 6 — Exercise 52: Safe String Copy

Concepts: Strings, pointers, buffer overflow, null termination and memory safety.

1. Objective
Write a C program to safely copy a source string into a destination buffer without causing buffer overflow. Ensure the destination string is always null-terminated when the destination is valid and has nonzero capacity.

2. Input
char source[] = "MOTOR_START";
char destination[8];

The source contains 11 characters, but the destination can store only seven characters and one null character.

- Source buffer - 12 bytes 
    [0] [1] [2] [3] [4] [5] [6] [7] [8] [9] [10] [11] 
    'M' 'O' 'T' 'O' 'R' '_' 'S' 'T' 'A' 'R' 'T'  '\0'
                            |
                Copy a maximum of 7 characters 
                
- Destination buffer - 8 bytes 
    [0] [1] [2] [3] [4] [5] [6] [7] 
    'M' 'O' 'T' 'O' 'R' '_' 'S' '\0' 
    
Result: "MOTOR_S" - safely truncated and null-terminated. 

3. Programming requirements
- Implement the following function:
uint16_t SafeStringCopy(char *dest,
                        const char *src,
                        uint16_t dest_size);
                        
Conditions:
- Do not use strcpy(), strncpy() or memcpy().
- Use pointers and loops.
- Copy a maximum of dest_size - 1 characters.
- Append '\0' to the destination.
- Return the number of characters copied, excluding '\0'.
- Handle NULL pointers and zero destination size by returning zero without copying.
- Assume the source is null-terminated and the buffers do not overlap.

4. Expected output
Source String      : MOTOR_START
Destination Size   : 8
Destination String : MOTOR_S
Copied Characters  : 7
Copy Status        : TRUNCATED

5. Boundary test cases
Source	    Destination size	Destination	    Copied
"HELLO"	        10	            "HELLO"	        5
"HELLO"	        6	            "HELLO"	        5
"HELLO"	        4	            "HEL"	        3
"HELLO"	        1	            ""	            0
""	            5	            ""	            0
"HELLO"	        0	            No operation	0
NULL	        5	            No operation	0

6. Hints
- Copy the characters after validating the pointers and destination size:
while ((count < (dest_size - 1U)) &&
       (*src != '\0'))
{
    *dest = *src;

    dest++;
    src++;
    count++;
}

- Terminate the destination string:
*dest = '\0';

- Detect truncation in main():
source[copied_count] != '\0'

Target complexity: 
    O(n) time and O(1) auxiliary space.

Practical application: 
    UART command buffers, AT commands, LCD text buffers and diagnostic messages.

7. Key takeaways

Concept	                    Explanation
Maximum characters copied	dest_size - 1
Null termination	        *dest = '\0'
Buffer overflow protection	Boundary checking
Time complexity	            O(n)
Auxiliary space	            O(1)

Remember: Always reserve one byte for '\0' when copying C strings.

The function assumes a null-terminated source, accurate destination capacity and non-overlapping buffers. Invalid inputs leave the destination unchanged; validate them before printing the destination. 
Expected results are logically verified, not compiler-tested.


Your task: 
    Write the complete C program implementing SafeStringCopy().
