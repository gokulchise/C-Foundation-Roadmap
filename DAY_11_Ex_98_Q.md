Exercise 98: Integer Promotions and Expression Types

Concepts: Integer promotion, implicit type conversion, expression evaluation and arithmetic overflow.

1. Objective
Write a C program to demonstrate how smaller integer types are promoted during arithmetic and bitwise operations, and how incorrect expression types can cause unexpected results in embedded firmware.

2. Input
uint8_t a = 250U;
uint8_t b = 10U;

uint16_t x = 40000U;
uint16_t y = 30000U;

uint8_t reg = 0x0FU;

uint16_t p = 50000U;
uint16_t q = 50000U;

3. Integer promotion concept

        uint8_t a = 250;    [ 8-bits ]      uint8_t b = 10; 
                                |
                    Integer promotion to "int"
                                |
                     32-bit int expression 
                        250 + 10 = 260 
                                |
                    Conversion back to "uint8_t"
                                |
                                4 [ 260 % 256 ] 

4. Programming requirements
- Implement the following functions:
void DemonstrateAddition(void);
void DemonstrateBitwisePromotion(void);
void DemonstrateSafeMultiplication(void);

Conditions:
- Display the size of operands and arithmetic expressions using sizeof.
- Demonstrate addition of two uint8_t variables.
- Demonstrate addition of two uint16_t variables.
- Store the results in their original smaller types and observe truncation.
- Demonstrate integer promotion with the bitwise NOT operator (~).
- Multiply p and q safely using an explicit cast before multiplication.
- Use portable format specifiers.

5. Expected output
--- Integer Promotion ---

uint8_t Addition:
a + b             : 260
Operand Size      : 1 byte
Expression Size   : 4 bytes
uint8_t Result    : 4

uint16_t Addition:
x + y             : 70000
Operand Size      : 2 bytes
Expression Size   : 4 bytes
uint16_t Result   : 4464

--- Bitwise Promotion ---

Original Register : 0x0F
Promoted NOT      : 0xFFFFFFF0
8-bit NOT Result  : 0xF0

--- Safe Multiplication ---

Operand 1        : 50000
Operand 2        : 50000
Safe Result      : 2500000000

Integer Promotion Status: COMPLETED

6. Hints
- Check expression size:
sizeof(a + b)

- Demonstrate narrowing conversion:
uint8_t result = (uint8_t)(a + b);

- Perform 8-bit bitwise NOT:
uint8_t result = (uint8_t)(~reg);

- Safe multiplication:
uint32_t result = (uint32_t)p * q;

- Avoid the following expression because signed integer overflow can occur before assignment on the assumed platform:
uint32_t result = p * q;

7. Test cases
Expression	                        Expected result
uint8_t: 100 + 50	                150
uint8_t: 255 + 1	                0 after narrowing
uint8_t: 250 + 10	                4 after narrowing
uint16_t: 40000 + 30000	            4464 after narrowing
(uint8_t)~0x0F	                    0xF0
(uint32_t)50000 * 50000	            2500000000

Practical embedded applications: 
    ADC scaling, GPIO register operations, timer calculations, sensor data processing and communication packet calculations.

Implementation assumption: 
    C11 compiler with 8-bit bytes, 32-bit int and two's complement representation, as commonly used on STM32F407. Integer promotion behaviour may differ on 16-bit platforms such as MSP430.

Remember: 
    The destination variable's data type does not determine the type in which an arithmetic expression is evaluated.
