Exercise 112: Void Pointers and Generic Data Access

Concepts: Void pointers, type casting, generic functions, callbacks and safe memory access.

1. Objective
Write a C program to implement generic functions that can copy, access and display different data types using void pointers without duplicating processing logic.

2. Input
uint8_t  status = 25U;
uint16_t adc_value = 2048U;
uint32_t counter = 100000U;
float temperature = 36.5f;

uint16_t samples[] = {100, 200, 300, 400, 500};

3. Programming requirements
- Define the following status codes:
typedef enum
{
    GENERIC_SUCCESS,
    GENERIC_NULL_POINTER,
    GENERIC_INVALID_SIZE,
    GENERIC_OUT_OF_BOUNDS,
    GENERIC_OVERFLOW

} GenericStatus_t;

- Define a callback function type:
typedef void (*PrintCallback_t)(const void *data);

- Implement the following functions:
GenericStatus_t Generic_Copy(
    void *destination,
    size_t destination_size,
    const void *source,
    size_t source_size);

GenericStatus_t Generic_GetElement(
    const void *array,
    size_t length,
    size_t element_size,
    size_t index,
    const void **result);

GenericStatus_t Generic_PrintArray(
    const void *array,
    size_t length,
    size_t element_size,
    PrintCallback_t print_callback);

Conditions:
- Validate all pointer parameters, including callbacks.
- Reject zero element sizes and zero lengths.
- Prevent destination buffer overflow.
- Prevent overflow during offset and buffer-size calculations.
- Use memmove() for generic copying, including overlapping memory.
- Use unsigned char * for byte-wise pointer arithmetic.
- Preserve outputs on failure.
- Do not use dynamic memory allocation.

4. Void pointer concept

                                        void *ptr 
                                    Generic address 
                 __________________________|_________________________
                |               |                   |               |
            uint8_t         uint16_t            uint32_t           float 
              25             2048               100000             36.5 
            1 byte          2 bytes             4 bytes            4 bytes 

                        One pointer type -> Different object types 

    Typical object sizes on STM32F407. A void pointer does not retain information about the pointed-to data type.

5. Expected output
--- Void Pointers and Generic Data Access ---

Generic Copy Operations:

uint8_t Value  : 25
uint16_t Value : 2048
uint32_t Value : 100000
float Value    : 36.50

Generic Array Access:

Index 0 : 100
Index 2 : 300
Index 4 : 500
Index 5 : OUT_OF_BOUNDS

Generic Array Printing:

100 200 300 400 500

--- Boundary Tests ---

NULL Pointer Test        : PASSED
NULL Callback Test       : PASSED
Zero Size Test           : PASSED
Zero Length Test         : PASSED
Insufficient Buffer Test : PASSED
Offset Overflow Test     : PASSED
Overlapping Copy Test    : PASSED
Output Preservation Test : PASSED

Generic Data Access Status: COMPLETED

6. Test cases
Operation	                        Expected result
Copy uint8_t	                    25
Copy uint16_t	                    2048
Copy uint32_t	                    100000
Copy float	                        36.50
Access index 2	                    300
Access index 5	                    OUT_OF_BOUNDS
Zero element size	                INVALID_SIZE
Insufficient destination capacity	INVALID_SIZE
length * element_size overflow	    OVERFLOW
NULL callback	                    NULL_POINTER
Overlapping memory copy	            SUCCESS

7. Hints
- Generic memory copying:
memmove(destination, source, source_size);                

- Check multiplication overflow:
if (length > SIZE_MAX / element_size)
{
    return GENERIC_OVERFLOW;
}

Ensure element_size is nonzero before division.

- Generic element access:
const unsigned char *base = array;

*result = base + (index * element_size);

- Type-specific callback:
void Print_U16(const void *data)
{
    printf("%u ", (unsigned int)*(const uint16_t *)data);
}

8. Practical embedded applications
Application	                    Purpose
UART drivers	                Generic transmission buffers
DMA drivers	                    Generic memory interfaces
Sensor drivers	                Different sensor data types
RTOS message queues	            Generic object storage
Data logging	                Reusable data processing
Firmware middleware	            Type-independent APIs

Time complexity: O(n) for copying n bytes or traversing n elements with constant-time callbacks; O(1) for element access.
Auxiliary space: O(1) explicit working storage.

Implementation limitation: 
    The caller must supply valid objects, accurate buffer sizes and correctly matched callback types. A void * cannot determine the original data type, alignment or allocated memory size automatically.

Remember: 
    A void * can hold any object pointer, but it cannot be directly dereferenced. Standard C does not support arithmetic on void *.
