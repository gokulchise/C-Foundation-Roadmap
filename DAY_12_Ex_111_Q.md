Exercise 111: Const-Correct Pointer Interfaces

Concepts: Pointer to constant, constant pointer, constant pointer to constant and read-only API design.

1. Objective
Write a C program to implement const-correct pointer interfaces that prevent unintended data modification and pointer reassignment.

2. Input
int32_t sensor1 = 100;
int32_t sensor2 = 200;

const int32_t calibration_value = 1000;

int32_t samples[] = {10, 20, 30, 40, 50};

3. Programming requirements
- Define the following status codes:
typedef enum
{
    PTR_SUCCESS,
    PTR_NULL_POINTER,
    PTR_INVALID_LENGTH,
    PTR_OVERFLOW

} PointerStatus_t;

- Implement the following functions:
PointerStatus_t Sensor_Read(
    const int32_t *sensor,
    int32_t *output);

PointerStatus_t Sensor_Update(
    int32_t *const sensor,
    int32_t value);

PointerStatus_t Calibration_Read(
    const int32_t *const calibration,
    int32_t *output);

PointerStatus_t Buffer_Sum(
    const int32_t *buffer,
    size_t length,
    int32_t *sum);

Conditions:
- Validate all pointer parameters.
- Prevent modification of read-only data through source pointers.
- Demonstrate pointer reassignment restrictions.
- Reject zero-length buffers.
- Prevent signed integer overflow during summation.
- Preserve output values on failure.
- Do not cast away const.

4. Const pointer types
Declaration	                Modify value through pointer?	    Reassign pointer?
int32_t *ptr	                    Yes	                            Yes
const int32_t *ptr	                No	                            Yes
int32_t *const ptr	                Yes	                            No
const int32_t *const ptr	        No	                            No

    - const int32_t *ptr; 
            Pointer [Reassignable]      ->      Data [ Read-only access ] 

    - int32_t *const ptr; 
            Pointer [ Fixed ]           ->      Data [ Writable ] 

    - const int32_t *const ptr; 
            Pointer [ Fixed ]           ->      Data [ Read-only access ] 

5. Expected output
--- Const-Correct Pointer Interfaces ---

Sensor Read        : 100
Sensor Updated     : 500
Calibration Value  : 1000
Buffer Sum         : 150

--- Pointer Demonstration ---

Pointer to Constant:
Initial Value      : 500
Reassigned Value   : 200

Constant Pointer:
Updated Value      : 750

Constant Pointer to Constant:
Read-only Value    : 1000

--- Boundary Tests ---

NULL Pointer Test        : PASSED
Zero Length Test         : PASSED
Overflow Test            : PASSED
Output Preservation Test : PASSED

Const-Correct Status: COMPLETED

6. Test cases
Operation	                Expected result
Read valid sensor	        SUCCESS
Update writable sensor	    SUCCESS
Read constant calibration	SUCCESS
Sum {10,20,30,40,50}	    150
Sum {INT32_MAX,1}	        OVERFLOW
Sum {INT32_MIN,-1}	        OVERFLOW
Zero-length buffer	        INVALID_LENGTH
NULL pointer	            NULL_POINTER

7. Hints
- Pointer to constant:
const int32_t *ptr = &sensor1;

ptr = &sensor2;  // Allowed 

// *ptr = 300;   // Compilation error 

- Constant pointer:
int32_t *const ptr = &sensor1;

*ptr = 750;      // Allowed 

// ptr = &sensor2; // Compilation error 

- Constant pointer to constant:
const int32_t *const ptr = &calibration_value;

// *ptr = 500;     // Compilation error 
// ptr = &sensor1; // Compilation error 

Keep invalid statements commented out so the complete program compiles.

8. Practical embedded applications
Application	                Purpose
UART transmit API	        Protect transmission buffer contents
Sensor drivers	            Read-only sensor interfaces
Calibration tables	        Prevent unintended modification
Lookup tables	            Read-only data access
Peripheral drivers	        Fixed pointer references

Time complexity: O(1) for individual read/write operations; O(n) for buffer summation.
Auxiliary space: O(1).

Implementation note: 
    A const pointer parameter prevents local pointer reassignment inside the function. It does not prevent the caller from reassigning its own pointer. Similarly, a pointer-to-const restricts modification through that pointer, not necessarily through other writable references.

Remember: 
    const before * protects data access; const after * prevents pointer reassignment.
