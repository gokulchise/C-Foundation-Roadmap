Day 6 — Exercise 54: memcpy vs. memmove

Concepts: Memory copying, overlapping buffers, pointers and standard C library functions.

1. Objective
Write a C program to copy data between separate buffers using memcpy() and safely move data within the same buffer using memmove().

2. Input
char source[] = "ABCDEFGH";
char destination[9];

char right_buffer[] = "ABCDEFGH";
char left_buffer[]  = "ABCDEFGH";

3. Programming requirements

Perform the following three operations:

Operation	    Requirement
Memory copy	    Copy the entire source into destination using memcpy()
Move right	    Move the first four characters two positions right using memmove()
Move left	    Move four characters starting from index 2 to index 0 using memmove()

- Original buffer 
    [0] [1] [2] [3] [4] [5] [6] [7] 
    'A' 'B' 'C' 'D' 'E' 'F' 'G' 'H' 
-Move right by 2 positions:
    [0] [1] [2] [3] [4] [5] [6] [7] 
    'A' 'B' 'A' 'B' 'C' 'D' 'G' 'H' 
    ------- _______________
- Move left by 2 positions:
    [0] [1] [2] [3] [4] [5] [6] [7] 
    'C' 'D' 'E' 'F' 'E' 'F' 'G' 'H' 
    _______________ -------
    
Conditions:
- Use "stdio.h" and "string.h".
- Use "memcpy()"" only for non-overlapping memory regions.
- Use "memmove()"" for overlapping memory regions.
- Preserve null termination.
- Do not access memory outside the buffer.

4. Expected output

Original Buffer  : ABCDEFGH

After memcpy     : ABCDEFGH
After Move Right : ABABCDGH
After Move Left  : CDEFEFGH

5. Difference between memcpy and memmove
Parameter	            memcpy()	        memmove()
Non-overlapping memory	Supported	        Supported
Overlapping memory	    Undefined behavior	Supported
Null termination	    Not automatic	    Not automatic
Copy size	            Bytes	            Bytes
Header file	            string.h	        string.h

6. Hints
- Copy an entire buffer, including the null character:
memcpy(destination, source, sizeof(source));

- Move four bytes towards the right:
memmove(right_buffer + 2U, right_buffer, 4U);

- Move four bytes towards the left:
memmove(left_buffer, left_buffer + 2U, 4U);

Practical application: 
    UART receive buffers, packet processing, removing processed bytes from communication buffers and binary data manipulation.

Remember: 
    memmove() safely handles overlapping memory regions, 
    whereas memcpy() requires non-overlapping regions.

Your task: 
    Write the complete C program demonstrating all three operations.

