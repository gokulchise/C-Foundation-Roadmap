Exercise 100: Checked Narrowing Conversions

Concepts: Type casting, narrowing conversion, range validation and defensive programming.

1. Objective
Write a C program to safely convert larger integer types into smaller integer types without unintended data loss or truncation.

2. Input
- Perform the following conversions:
    Source type	    Destination type	Valid range
    uint32_t	    uint8_t	            0 to 255
    uint32_t	    uint16_t	        0 to 65535
    int32_t	        int16_t	            −32768 to 32767
    int32_t	        uint16_t	        0 to 65535

3. Programming requirements
- Define the following status codes:
typedef enum
{
    CONVERT_SUCCESS,
    CONVERT_OUT_OF_RANGE,
    CONVERT_NULL_POINTER

} ConvertStatus_t;

- Implement the following functions:
ConvertStatus_t Convert_U32ToU8(
    uint32_t input, uint8_t *output);

ConvertStatus_t Convert_U32ToU16(
    uint32_t input, uint16_t *output);

ConvertStatus_t Convert_S32ToS16(
    int32_t input, int16_t *output);

ConvertStatus_t Convert_S32ToU16(
    int32_t input, uint16_t *output);

Conditions:
- Validate the output pointer before accessing it.
- Check the destination type's minimum and maximum limits.
- Perform type casting only after successful validation.
- Preserve the previous output value if conversion fails.
- Use standard integer limit macros instead of hardcoded limits.
- Return an appropriate status code.

4. Narrowing conversion concept

            Unchecked conversion                    Checked conversion 
            uint32_t a = 300;                       uint32_t b = 300;
            0x0000012C                              Maximum allowed: 255 
                |                                       |
            Cast to uint8_t                         Range validation 
                44 [ 0x2C ]                             |
              DATA LOSS                             Rejected [ Output unchanged ] 

5. Expected output
--- Checked Narrowing Conversions ---

uint32_t -> uint8_t:
100   : SUCCESS, Output = 100
255   : SUCCESS, Output = 255
256   : OUT_OF_RANGE
300   : OUT_OF_RANGE

uint32_t -> uint16_t:
50000 : SUCCESS, Output = 50000
65535 : SUCCESS, Output = 65535
65536 : OUT_OF_RANGE

int32_t -> int16_t:
-1000  : SUCCESS, Output = -1000
-32768 : SUCCESS, Output = -32768
32767  : SUCCESS, Output = 32767
32768  : OUT_OF_RANGE
-32769 : OUT_OF_RANGE

int32_t -> uint16_t:
1000  : SUCCESS, Output = 1000
65535 : SUCCESS, Output = 65535
-1    : OUT_OF_RANGE
65536 : OUT_OF_RANGE

NULL Pointer Test       : PASSED
Output Preservation Test: PASSED

Checked Conversion Status: COMPLETED

65535 : SUCCESS, Output = 65535
-1    : OUT_OF_RANGE
65536 : OUT_OF_RANGE

NULL Pointer Test       : PASSED
Output Preservation Test: PASSED

Checked Conversion Status: COMPLETED


6. Hints
- Pointer validation:
if (output == NULL)
{
    return CONVERT_NULL_POINTER;
}

- Range validation:
if (input > UINT8_MAX)
{
    return CONVERT_OUT_OF_RANGE;
}

- Safe conversion:
*output = (uint8_t)input;

return CONVERT_SUCCESS;

7. Boundary test cases
    Conversion	        Input	                Expected status
    U32 → U8	        0	                    SUCCESS
    U32 → U8	        255	                    SUCCESS
    U32 → U8	        256	                    OUT_OF_RANGE
    U32 → U16	        UINT32_MAX	            OUT_OF_RANGE
    S32 → S16	        INT16_MIN	            SUCCESS
    S32 → S16	        INT32_MIN	            OUT_OF_RANGE
    S32 → U16	        −1	                    OUT_OF_RANGE
    S32 → U16	        65535	                SUCCESS
    Any conversion	    NULL output pointer	    NULL_POINTER

Time complexity: O(1) per conversion.
Auxiliary space: O(1).

Practical embedded applications: 
    ADC data conversion, UART packet serialization, PWM duty cycle configuration, peripheral register configuration and sensor data processing.

Implementation assumption: 
    Failed conversions are rejected rather than saturated or truncated.

Remember: 
    An explicit type cast does not guarantee that the destination type can represent the original value. Always validate the range before narrowing.
