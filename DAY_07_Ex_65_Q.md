Day 7 — Exercise 65: Const Pointers and Ownership

Concepts: Const correctness, read-only data, constant pointers, ownership and pointer lifetime.

1. Objective
Write a C program to demonstrate different types of const pointers and implement safe read-only access, data modification and buffer copying.

2. Input
uint16_t sensor_data[] = {100U, 200U, 300U, 400U};

uint16_t backup_data[4] = {0U};

- Declare the following three pointer types:
const uint16_t *ptr1 = sensor_data;

uint16_t *const ptr2 = sensor_data;

const uint16_t *const ptr3 = sensor_data;

3. Visual representation

    const uint16_t *ptr1; 
        
        ptr1 (Reassignable,     -------->   100 ( Read only, Access through ptr1 )
              Pointer mutable)
    _______________________________________________________________________________
    uint16_t *const ptr2;
    
        ptr2 (Fixed address, pointer const) ----> 100 ( Read / Write, access through ptr2)
    _______________________________________________________________________________
    const uint16_t *const ptr3;
    
        ptr3 (Fixed address, pointer const) ----> 100 (Read only, access through ptr3) 
        
    _______________________________________________________________________________
    
Pointer type	            Change address	Modify data through pointer
const uint16_t *ptr1	        Yes	                No
uint16_t *const ptr2	        No	                Yes
const uint16_t *const ptr3	    No	                No

4. Programming requirements
- Implement the following functions:
void PrintSensorData(const uint16_t *data,
                     uint16_t length);

uint8_t UpdateSensorValue(uint16_t *data,
                          uint16_t length,
                          uint16_t index,
                          uint16_t value);

uint8_t CopySensorData(uint16_t *dest,
                       uint16_t dest_size,
                       const uint16_t *src,
                       uint16_t src_size);
                       
Function	            Purpose
PrintSensorData()	    Read and display sensor data
UpdateSensorValue()	    Modify a specified sensor value
CopySensorData()	    Safely copy data into another buffer

Conditions:
- Validate NULL pointers and array boundaries.
- Use const for read-only function parameters.
- Update sensor index 1 from 200 to 250.
- Copy the updated sensor data into backup_data.
- Reject copying when destination capacity is insufficient.
- Return 1U for successful update or copy; otherwise return 0U without modifying the destination.
- Do not use dynamic memory allocation or cast away const.
- Assume non-overlapping source and destination arrays.

5. Expected output

Original Sensor Data:
100 200 300 400

Pointer 1 Value : 100
Pointer 1 After Reassignment : 200

Pointer 2 Modified Value : 150
Pointer 3 Value          : 150

Sensor Update Status : SUCCESS

Updated Sensor Data:
150 250 300 400

Copy Status : SUCCESS

Backup Sensor Data:
150 250 300 400

Invalid Index Update : FAILED
Insufficient Buffer  : FAILED

6. Hints
- Change a pointer to const data:
ptr1 = &sensor_data[1];

- Modify data using a constant pointer:
*ptr2 = 150U;

- Validate array index before updating:
if ((data == NULL) || (index >= length))
{
    return 0U;
}

- Validate destination capacity:
if (dest_size < src_size)
{
    return 0U;
}

Here, dest_size and src_size represent the number of array elements, not bytes.

7. Boundary test cases
Operation	    Condition	                    Result
Update	        Index = 0	                    Success
Update	        Index = 3	                    Success
Update	        Index = 4	                    Failure
Copy	        Source = 4, destination = 4	    Success
Copy	        Source = 4, destination = 3	    Failure
Update / Copy	NULL pointer	                Failure

8. Pointer ownership

Concept	                        Description
Owner	                        Responsible for the storage and its lifetime
Read-only borrowed pointer	    Reads data without modifying it
Mutable borrowed pointer	    Can modify existing data
Ownership transfer	            Transfers responsibility for a resource
Dangling pointer	            References storage whose lifetime has ended

In this exercise, main() owns both arrays. The functions only borrow their addresses and do not take ownership.

Practical embedded applications: 
    Sensor drivers, HAL APIs, lookup tables, configuration parameters and communication buffers.

Remember: 
    const controls modification permissions. It does not guarantee ownership, memory lifetime or thread safety.

9. Key takeaways
Function	            Time complexity	    Auxiliary space
PrintSensorData()	    O(n)	            O(1)
UpdateSensorValue()	    O(1)	            O(1)
CopySensorData()	    O(n)	            O(1)

Your task: 
    Write the complete C program implementing all three functions and demonstrating the three const pointer types.
