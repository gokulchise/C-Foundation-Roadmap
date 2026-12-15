Exercise 114: Strict Aliasing and Safe Type Reinterpretation

Concepts: Strict aliasing, effective types, object representation, type punning and memcpy().

1. Objective
Write a C program to safely reinterpret a floating-point value as a 32-bit unsigned integer and vice versa without violating strict aliasing rules.

Also, extract the individual bytes of an integer's object representation.

2. Input
float temperature = 25.5f;

uint32_t raw_bits = 0x3F800000U;
uint32_t register_value = 0x12345678U;

uint8_t bytes[4] = {0};

3. Programming requirements
- Define the following status codes:
typedef enum
{
    TYPE_SUCCESS,
    TYPE_NULL_POINTER,
    TYPE_INVALID_SIZE

} TypeStatus_t;

- Implement the following functions:
TypeStatus_t Float_ToBits(
    const float *value,
    uint32_t *result);

TypeStatus_t Bits_ToFloat(
    const uint32_t *bits,
    float *result);

TypeStatus_t Integer_ToBytes(
    const uint32_t *value,
    uint8_t *buffer,
    size_t buffer_size);

Conditions:
- Validate all pointer parameters.
- Use memcpy() for safe type reinterpretation.
- Verify that sizeof(float) equals sizeof(uint32_t).
- Validate destination buffer capacity.
- Do not dereference incompatible pointer types.
- Preserve output values on failure.
- Do not use dynamic memory allocation.

4. Type reinterpretation concept

                                    float - 25.5f 
                                        |
                        memcpy() - Copy the bit representation 

        0           10000011                    10011000000000000000000
        Sign        Exponent                    Mantissa 
                                        |
                            uint32_t - 0x41CC0000
        Same 32-bit representation, different interpretation. Assumes IEEE 754 binary32.

5. Expected output                
--- Strict Aliasing and Type Reinterpretation ---

Float to Integer Bits:

Float Value     : 25.50
Bit Pattern     : 0x41CC0000

Integer Bits to Float:

Bit Pattern     : 0x3F800000
Float Value     : 1.00

Integer to Bytes:

Integer Value   : 0x12345678

Byte 0          : 0x78
Byte 1          : 0x56
Byte 2          : 0x34
Byte 3          : 0x12

--- Boundary Tests ---

NULL Pointer Test        : PASSED
Invalid Buffer Size Test : PASSED
Round Trip Test          : PASSED
Output Preservation Test : PASSED

Type Reinterpretation Status: COMPLETED

6. Test cases
Operation	                    Expected result
Float bits of 25.5f	            0x41CC0000
Float bits of 1.0f	            0x3F800000
Float bits of -1.0f	            0xBF800000
Float bits of 0.0f	            0x00000000
Convert 0x3F800000 to float	    1.0
Float → Bits → Float	        Original value
Destination buffer size 3	    INVALID_SIZE
NULL pointer	                NULL_POINTER

7. Hints
- Unsafe type reinterpretation:
// Do not use this approach 
uint32_t bits = *(uint32_t *)&temperature;

Accessing a float through an incompatible integer pointer violates strict aliasing rules.

- Safe type reinterpretation:
uint32_t bits;

memcpy(&bits, &temperature, sizeof(bits));

- Extract object representation:
memcpy(buffer, value, sizeof(*value));

- Understand the difference:
(uint32_t)25.5f   // Numerical conversion: 25 

// memcpy(): bit reinterpretation: 0x41CC0000 

8. Practical embedded applications
Application	                    Purpose
Sensor drivers	                Floating-point data representation
UART/SPI communication	        Binary data serialization
EEPROM and Flash	            Configuration data storage
CAN communication	            Sensor data encoding
Firmware diagnostics	        Inspect raw bit patterns
Compiler optimization	        Avoid strict aliasing violations

Time complexity: O(1).
Auxiliary space: O(1).

Implementation assumption: 
    The expected bit patterns assume IEEE 754 binary32 floating-point representation with compatible integer and floating-point byte ordering. The expected byte sequence assumes a little-endian platform such as STM32F407. memcpy() preserves the native object representation; it does not perform endian conversion.

Remember: 
    Type casting converts values; memcpy() can preserve their underlying bit representations without violating strict aliasing rules.

