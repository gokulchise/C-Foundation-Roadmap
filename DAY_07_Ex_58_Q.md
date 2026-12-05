Day 7 — Exercise 58: Dynamic Allocation and Cleanup

Concepts: Heap memory, malloc(), calloc(), realloc(), free() and memory leaks.

1. Objective
Write a C program to dynamically allocate memory for sensor readings, resize the allocated memory, and release it safely after use.

2. Input
uint16_t initial_size = 4U;
uint16_t new_size = 6U;

uint16_t *sensor_data = NULL;

- Initial sensor readings:
100 200 300 400

- Additional sensor readings:
500 600

3. Programming requirements

Operation	        Requirement
malloc()	        Allocate memory for four readings
Store data	        Assign 100, 200, 300 and 400
realloc()	        Resize memory to hold six readings
Update data	        Append 500 and 600
free()	            Release allocated memory
calloc()	        Separately allocate four zero-initialized readings

- Step 1 - malloc(): 
    100     200     300     400 
    8 bytes allocated and populated 
    
- Step 2 - realloc():
    100     200     300     400     500     600 
    12 bytes allocated, original reading preserved and new readings appended. 
    
- Step 3 - free().
    Memory released => sensor_data = NULL 
    
Conditions:
- Use stdio.h, stdint.h and stdlib.h.
- Check allocation failure using NULL.
- Use a temporary pointer for realloc().
- Release allocated memory on every exit path.
- Set pointers to NULL after freeing.
- Do not access released memory.

4. Expected output

Memory Allocation : SUCCESS
Allocated Bytes   : 8

Initial Sensor Data:
100 200 300 400

Memory Reallocation : SUCCESS
Allocated Bytes     : 12

Updated Sensor Data:
100 200 300 400 500 600

Memory Released Successfully

Calloc Sensor Data:
0 0 0 0

Memory Released Successfully

5. Hints
- Allocate memory:
sensor_data = malloc(initial_size * sizeof(*sensor_data));

- Validate allocation:
if (sensor_data == NULL)
{
    return 1;
}

- Resize memory safely:
uint16_t *temp = realloc(sensor_data,
                         new_size * sizeof(*sensor_data));
                         
Update sensor_data only when temp is not NULL. If reallocation fails, release the original allocation before exiting.

- Release memory:
free(sensor_data);
sensor_data = NULL;

- Allocate zero-initialized memory:
sensor_data = calloc(initial_size, sizeof(*sensor_data));

6. Key differences

Function	Purpose	                            Initial contents
malloc()	Allocate memory	                    Indeterminate
calloc()	Allocate zero-initialized memory	All bytes zero
realloc()	Resize allocated memory	            Existing data preserved; additional bytes uninitialized
free()	    Release allocated memory	        Not accessible afterward

Practical applications: 
    Variable-length communication packets, sensor data storage and dynamic diagnostic buffers.

Embedded firmware note: 
    Dynamic allocation can introduce heap fragmentation, allocation failures and unpredictable execution latency. Fixed-size buffers and memory pools are generally preferred in resource-constrained real-time systems.

7. Common memory management mistakes

Mistake	                                                Consequence
Missing free()	                                        Memory leak
Accessing memory after free()	                        Use-after-free
Calling free() twice on the same allocation	            Double-free
Missing NULL validation	                                Potential invalid memory access
Directly assigning realloc() to the original pointer	Potential memory leak on failure
Reading uninitialized allocated memory	                Indeterminate values

Incorrect vs. correct realloc()
- Incorrect:
sensor_data = realloc(sensor_data, new_size * sizeof(uint16_t));

- Correct:
temp = realloc(sensor_data, new_size * sizeof(uint16_t));

if (temp != NULL)
{
    sensor_data = temp;
    temp = NULL;
}

On failure, the original pointer is preserved and can still be used or freed.

8. Key takeaways

Function	Header	    Purpose
malloc()	stdlib.h	Allocate memory
calloc()	stdlib.h	Allocate zero-initialized memory
realloc()	stdlib.h	Resize memory
free()	    stdlib.h	Release memory

Embedded firmware note: 
    Dynamic memory allocation can introduce heap fragmentation, unpredictable execution latency and allocation failures. Fixed-size buffers and memory pools are often preferable in resource-constrained real-time systems.

Remember: 
    Allocate → Validate → Initialize → Use → Release → Set pointer to NULL.

Your task: 
    Write the complete C program demonstrating all four dynamic memory management functions.
