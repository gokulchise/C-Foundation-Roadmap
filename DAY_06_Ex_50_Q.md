Day 6 — Exercise 50: Pointer-based Array Traversal

Concepts: Pointers, pointer arithmetic, dereferencing, arrays and memory addresses.

1. Objective
Write a C program to traverse an array, calculate its sum and average, and count even and odd elements using pointers instead of array indexing.

2. Input
uint16_t data[] = {10, 25, 30, 45, 50, 65};

- Pointer-based traversal 
    [0]     [1]     [2]     [3]     [4]     [5] 
    10      25      30      45      50      65 
    0x1000  0x1002  0x1004  0x1006  0x1008  0x100A
    |
    ptr 
    
Current value (*ptr) = 10   -> ptr++ -> Current value (*ptr) = 25 => Running sum = 35..

3. Programming requirements
Implement the following five functions:

void PrintArray(const uint16_t *ptr, uint16_t size);

uint32_t CalculateSum(const uint16_t *ptr, uint16_t size);

uint16_t CalculateAverage(const uint16_t *ptr, uint16_t size);

uint16_t CountEven(const uint16_t *ptr, uint16_t size);

uint16_t CountOdd(const uint16_t *ptr, uint16_t size);

Function	        Purpose
PrintArray()	    Display all elements
CalculateSum()	    Calculate the total sum
CalculateAverage()	Calculate the integer average
CountEven()	        Count even numbers
CountOdd()	        Count odd numbers

Conditions:
- Use pointer dereferencing (*ptr) and pointer increment (ptr++).
- Do not use array indexing (arr[i]) inside the functions.
- Do not modify the original array.
- Use uint32_t for summation.
- Do not use floating-point arithmetic.
- Handle NULL pointers and zero-size arrays safely by returning zero from calculation functions and performing no operation in PrintArray().

4. Expected output

Array Elements:
10 25 30 45 50 65

Total Elements : 6
Sum            : 225
Average        : 37
Even Count     : 3
Odd Count      : 3

5. Boundary test cases
Input array	    Sum	    Average	    Even	Odd
10, 20, 30	    60	    20	        3	    0
11, 21, 31	    63	    21	        0	    3
1, 2, 3, 4	    10	    2	        2	    2
100	            100	    100	        1	    0
65535, 65535	131070	65535	    0	    2
Empty array	    0	    0	        0	    0

6. Hints
- Access the current element:
value = *ptr;

- Move to the next element:
ptr++;

- Accumulate the value:
sum += *ptr;

- Check whether a value is even:
(*ptr & 0x01U) == 0U

Target complexity: 
    O(n) time and O(1) auxiliary space per function.

Practical application: 
    UART buffers, ADC sample processing, DMA buffers and sensor data processing.

Your task: 
    Write the complete C program implementing all five functions using pointer arithmetic.
