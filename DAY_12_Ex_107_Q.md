Exercise 107: Pointer Validation and Safe Dereferencing

Concepts: Pointer validation, NULL pointers, dereferencing, const correctness and defensive programming.

1. Objective
Write a C program to safely read, write and copy integer values using pointers while preventing NULL pointer dereferencing.

2. Input
int32_t sensor_value = 250;
int32_t output = 0;

int32_t *sensor_ptr = &sensor_value;
int32_t *null_ptr = NULL;

3. Programming requirements
- Define the following status codes:
typedef enum
{
    PTR_SUCCESS,
    PTR_NULL_POINTER

} PointerStatus_t;

- Implement the following functions:
PointerStatus_t Pointer_Read(
    const int32_t *source,
    int32_t *output);

PointerStatus_t Pointer_Write(
    int32_t *destination,
    int32_t value);

PointerStatus_t Pointer_Copy(
    const int32_t *source,
    int32_t *destination);

Conditions:
- Validate every pointer before dereferencing.
- Use const for read-only source pointers.
- Preserve destination values if an operation fails.
- Return an appropriate status code.
- Support copying a variable to itself.
- Do not use dynamic memory allocation.

4. Expected output
--- Safe Pointer Operations ---

Initial Sensor Value : 250

Read Operation:
Status               : SUCCESS
Output               : 250

Write Operation:
Status               : SUCCESS
Updated Sensor Value : 500

Copy Operation:
Status               : SUCCESS
Copied Value         : 500

--- Boundary Tests ---

NULL Source Test      : PASSED
NULL Destination Test : PASSED
NULL Output Test      : PASSED
Self Copy Test        : PASSED
Preservation Test     : PASSED

Safe Pointer Status: COMPLETED

5. Test cases
Operation	    Input	                    Expected result
Read	    Valid source and output	        SUCCESS
Read	    NULL source	                    NULL_POINTER
Read	    NULL output	                    NULL_POINTER
Write	    Valid destination, 500	        SUCCESS
Write	    NULL destination	            NULL_POINTER
Copy	    Valid source and destination	SUCCESS
Copy	    NULL source	                    NULL_POINTER
Copy	    NULL destination	            NULL_POINTER
Copy	    Same source and destination	    SUCCESS

6. Hints
- Pointer validation:
if ((source == NULL) || (output == NULL))
{
    return PTR_NULL_POINTER;
}

- Safe dereferencing:
*output = *source;

return PTR_SUCCESS;

- Safe writing:
*destination = value;

7. Practical embedded applications
Application	            Purpose
Sensor drivers	        Safe output parameter handling
GPIO drivers	        Pointer-based data access
Configuration modules	Safe parameter updates
Communication drivers	Validate buffer pointers
Firmware APIs	        Defensive programming

Time complexity: O(1).
Auxiliary space: O(1).

Implementation limitation: 
    NULL validation cannot detect dangling, misaligned or otherwise invalid non-NULL pointers. The caller must provide valid, accessible objects.

Remember: 
    Validate → Dereference → Return status.