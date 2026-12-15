Exercise 110: Double Pointers and Pointer Modification

Concepts: Double pointers, pointer reassignment, pointer modification and defensive programming.

1. Objective
Write a C program to modify a caller's pointer, update the pointed-to value, swap two pointers and reset a pointer using double-pointer interfaces.

2. Input
int32_t sensor1 = 100;
int32_t sensor2 = 200;

int32_t *ptr1 = &sensor1;
int32_t *ptr2 = &sensor2;

3. Programming requirements
- Define the following status codes:
typedef enum
{
    PTR_SUCCESS,
    PTR_NULL_POINTER

} PointerStatus_t;

- Implement the following functions:
PointerStatus_t Pointer_Assign(
    int32_t **ptr,
    int32_t *target);

PointerStatus_t Pointer_UpdateValue(
    int32_t **ptr,
    int32_t value);

PointerStatus_t Pointer_Swap(
    int32_t **ptr1,
    int32_t **ptr2);

PointerStatus_t Pointer_Reset(
    int32_t **ptr);

Conditions:
- Validate double pointers before dereferencing.
- Validate inner pointers before accessing integer values.
- Reject a NULL target in Pointer_Assign().
- Swap pointer addresses, not integer values.
- Allow swapping NULL inner pointers.
- Reset pointers to NULL without modifying their original objects.
- Preserve existing values and pointers on failure.
- Do not use dynamic memory allocation.

4. Double-pointer concept

    int32_t** pp = &ptr1;       ->      int32_t* ptr1 = &sensor1;       ->          int32_t sensor1 = 100; 
            pp                                  *pp                                     **pp 
            Pointer             ->              Pointer                 ->              Value 
    A double pointer stores the address of another pointer.

5. Expected output

--- Double Pointer Operations ---

Initial Values:
ptr1 -> 100
ptr2 -> 200

After Assigning ptr1 to sensor2:
ptr1 -> 200

After Updating Value to 500:
sensor1 = 100
sensor2 = 500

After Restoring ptr1 and Swapping Pointers:
ptr1 -> 500
ptr2 -> 100

After Resetting ptr1:
ptr1 -> NULL
ptr2 -> 100

--- Boundary Tests ---

NULL Outer Pointer Test : PASSED
NULL Inner Pointer Test : PASSED
NULL Target Test        : PASSED
Self Swap Test          : PASSED
NULL Swap Test          : PASSED
Preservation Test       : PASSED

Double Pointer Status: COMPLETED

6. Test cases
Operation	                                Expected result
Assign valid target	                        SUCCESS
Assign NULL target	                        NULL_POINTER
Update valid inner pointer	                SUCCESS
Update NULL inner pointer	                NULL_POINTER
Swap two valid pointers	                    SUCCESS
Swap a pointer with itself	                SUCCESS
Swap with NULL inner pointer	            SUCCESS
Reset pointer	                            SUCCESS
Reset already NULL inner pointer	        SUCCESS
NULL outer pointer	                        NULL_POINTER

7. Hints
- Modify the caller's pointer:
*ptr = target;

- Modify the original integer value:
**ptr = value;

- Swap two pointers:
int32_t *temp = *ptr1;

*ptr1 = *ptr2;
*ptr2 = temp;

- Reset a pointer:
*ptr = NULL;

8. Practical embedded applications
Application	                Purpose
UART drivers	            Receive buffer pointer management
DMA	                        Ping-pong buffer swapping
Sensor drivers	            Active sensor selection
Linked lists	            Head pointer modification
Firmware middleware	        Active buffer reassignment

Time complexity: O(1).
Auxiliary space: O(1).

Implementation limitation: 
    The caller must provide valid pointer objects and valid target addresses. Resetting a pointer does not release memory or destroy the original object.

Remember: 
    ptr accesses the pointer address, *ptr accesses the inner pointer, and **ptr accesses the original value when ptr is a double pointer.
