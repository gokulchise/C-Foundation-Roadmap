Exercise 97: Integer Types, Ranges and Portability

Concepts: Fixed-width integers, signed and unsigned ranges, sizeof(), <stdint.h>, <limits.h> and portability.

1. Objective
Write a C program to display the size, bit width, minimum value and maximum value of standard and fixed-width integer data types.

Understand why fixed-width integers are preferred in embedded firmware when an exact bit width is required.
2. Input
Use the following integer types:
- Standard types	        Fixed-width types
    char	                int8_t
    short	                uint8_t
    int	                    int16_t
    long	                uint16_t
    long long	            int32_t
    unsigned int	        uint32_t
    unsigned long	        int64_t
    unsigned long long	    uint64_t

3. Programming requirements
- Include the following header files:
#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <inttypes.h>

- Implement these functions:
void PrintStandardIntegerTypes(void);

void PrintFixedWidthIntegerTypes(void);

void VerifyIntegerWidths(void);

Conditions:
- Calculate memory size using sizeof.
- Calculate bit width using CHAR_BIT.
- Obtain minimum and maximum values using standard macros.
- Use portable printf() format specifiers.
- Verify fixed-width integer sizes using _Static_assert.
- Do not hardcode integer ranges.

4. Expected output
- Example output for fixed-width integer types on a system with 8-bit bytes:

Fixed-Width Integer Types:

Type       Bytes  Bits  Minimum               Maximum
int8_t     1      8     -128                  127
uint8_t    1      8     0                     255
int16_t    2      16    -32768                32767
uint16_t   2      16    0                     65535
int32_t    4      32    -2147483648           2147483647
uint32_t   4      32    0                     4294967295
int64_t    8      64    -9223372036854775808  9223372036854775807
uint64_t   8      64    0                     18446744073709551615

Integer Width Verification: PASSED

Standard integer type sizes may vary depending on the compiler and target architecture.

5. Integer range representation

- 8-bit unsigned integer — uint8_t
    
    B7      B6      B5      B4      B3      B2      B1      B0 
    1       1       1       1       1       1       1       1 

    - Minimum = 0
    - Maximum = 255 

- 8-bit signed integer — int8_t

    B7      B6      B5      B4      B3      B2      B1      B0 
    0       1       1       1       1       1       1       1 
    |
Sign bit 

    - Minimum = -128 
    - Maximum = 127 

6. Hints
- Calculate bit width:
    sizeof(uint32_t) * CHAR_BIT

- Obtain integer limits:
INT8_MIN
INT8_MAX
UINT8_MAX
INT32_MIN
INT32_MAX
UINT32_MAX

- Portable format specifiers:
printf("%" PRId32, INT32_MAX);

printf("%" PRIu64, UINT64_MAX);

- Compile-time verification:
_Static_assert(sizeof(uint32_t) * CHAR_BIT == 32,
               "Invalid integer width");

7. Practical embedded applications

- Application	                    Suitable data type
UART received byte	                uint8_t
12-bit ADC raw reading	            uint16_t
Signed temperature reading	        int16_t
STM32 peripheral register value	    uint32_t
System tick counter	                uint32_t
Large accumulated energy value	    uint64_t

Implementation assumption: 
    Use a C11-compatible compiler providing all eight fixed-width integer types.

Remember: 
    Never assume that "int or long" has the same size on every microcontroller or compiler.

Your task: 
    Write the complete C program implementing all three functions.