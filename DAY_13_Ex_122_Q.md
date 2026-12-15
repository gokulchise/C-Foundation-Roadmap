Exercise 122: Object Lifetime and Dangling Pointers

Concepts: Object lifetime, dangling pointers, automatic storage, static storage and caller-owned memory.

1. Objective
Write a C program to demonstrate object lifetime and implement safe pointer-based interfaces that avoid returning addresses of expired local variables.

2. Input
int32_t sensor_value = 250;
int32_t output = 0;

int32_t *dynamic_value = NULL;
const int32_t *static_ptr = NULL;

3. Programming requirements
- Define the following status codes:
typedef enum
{
    MEMORY_SUCCESS,
    MEMORY_NULL_POINTER,
    MEMORY_ALLOCATION_FAILED,
    MEMORY_ALREADY_ALLOCATED

} MemoryStatus_t;

- Implement the following functions:
// Return a local value safely 
int32_t Sensor_GetByValue(void);

// Store a value in caller-owned memory 
MemoryStatus_t Sensor_GetByOutput(int32_t *output);

// Return a pointer to a static object 
const int32_t *Sensor_GetStatic(void);

// Allocate an integer object 
MemoryStatus_t Memory_Allocate(
    int32_t **ptr, int32_t value);

// Release memory and reset the caller's pointer 
MemoryStatus_t Memory_Release(int32_t **ptr);

Conditions:
- Never return the address of an automatic local variable.
- Return sensor values safely by value or output parameter.
- Demonstrate the lifetime of a static local object.
- Validate pointer parameters.
- Check malloc() results before accessing memory.
- Prevent accidental repeated allocation through an owning pointer.
- Set the owning pointer to NULL after free().
- Allow repeated release of an already NULL owning pointer.
- Preserve existing state when an operation fails.

4. Object lifetime concept

                        Function entry              Function return 
    Automatic                 |------------Alive-----------|---Expired---
    Static              |--------Entire program lifetime-----------------|
    Allocated                       |------------Alive------------|    
                            malloc()                               free() 
                        ------------------------------------------------->
                                    Program execution time   

    A pointer must not be dereferenced after the lifetime of its referenced object ends.

5. Expected output
--- Object Lifetime and Dangling Pointers ---

--- Safe Value Access ---

Return by Value       : 250
Caller-Owned Output   : 250
Static Object Value   : 500

--- Dynamic Memory Operations ---

Memory Allocation     : SUCCESS
Allocated Value       : 750
Repeated Allocation   : ALREADY_ALLOCATED
Memory Release        : SUCCESS
Pointer After Release : NULL

--- Verification ---

Return by Value Test     : PASSED
Caller-Owned Memory Test : PASSED
Static Lifetime Test     : PASSED
NULL Pointer Test        : PASSED
Repeated Allocation Test : PASSED
Repeated Release Test    : PASSED
State Preservation Test  : PASSED

Object Lifetime Status: COMPLETED

6. Test cases
Operation	                        Expected result
Return sensor value	                250
Write to caller-owned output	    250
Return static object pointer	    Valid pointer to 500
Allocate integer	                SUCCESS
Repeated allocation	                ALREADY_ALLOCATED
Release allocated memory	        Pointer becomes NULL
Release again	                    SUCCESS
NULL outer pointer	                NULL_POINTER
Allocation failure	                ALLOCATION_FAILED

7. Hints
- Unsafe approach — do not execute:
int32_t *Unsafe_GetValue(void)
{
    int32_t value = 250;

    return &value;  // Object lifetime ends on return 
}

- Safe caller-owned storage:
*output = 250;

- Static object lifetime:
static const int32_t value = 500;

return &value;

- Safe memory release after pointer validation:
free(*ptr);

*ptr = NULL;

8. Practical embedded applications
Application	                Purpose
Sensor drivers	            Safe output interfaces
UART drivers	            Persistent communication buffers
DMA	                        Valid buffer lifetime
RTOS	                    Safe task parameter storage
Configuration modules	    Persistent configuration objects
Firmware middleware	        Memory ownership management

Time complexity: O(1) for fixed-size value access; allocation and release depend on the allocator.
Auxiliary space: O(1).

Implementation assumptions: 
    Each dynamically allocated object has a single owning pointer. Dynamic allocation is included for learning purposes; static allocation is often preferable in deterministic embedded firmware.

Important: 
    Setting the owning pointer to NULL after free() does not invalidate other pointer variables automatically. Any aliases to the released object must also stop being used.

Remember: 
    A pointer can outlive the object it references. Always ensure that the referenced object is still alive before accessing it.
