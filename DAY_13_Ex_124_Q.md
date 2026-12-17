Exercise 124: Structure Padding and Memory Alignment

Concepts: Structure padding, member alignment, sizeof(), _Alignof(), offsetof() and memory optimization.

1. Objective
Write a C program to analyze structure padding, identify unused memory bytes and reduce structure size by rearranging its members without using packed structures.

2. Input
- Unoptimized structure:
typedef struct
{
    uint8_t  device_id;
    uint32_t timestamp;
    uint8_t  status;
    uint16_t temperature;
    uint32_t counter;

} SensorData_t;

- Optimized structure:
typedef struct
{
    uint32_t timestamp;
    uint32_t counter;
    uint16_t temperature;
    uint8_t  device_id;
    uint8_t  status;

} SensorDataOptimized_t;

3. Programming requirements
- Implement the following functions:
void Structure_AnalyzeOriginal(void);

void Structure_AnalyzeOptimized(void);

void Structure_Compare(size_t count);

Conditions:
- Calculate structure sizes using sizeof().
- Determine alignment requirements using _Alignof().
- Calculate member offsets using offsetof().
- Calculate total padding bytes.
- Calculate memory savings for 1000 structure objects.
- Calculate percentage of memory saved.
- Verify that both structures store the same member values.
- Do not use #pragma pack or __attribute__((packed)).
- Do not use dynamic memory allocation.

4. Structure memory layout

    Original structure - 16 bytes 

    0       1       2       3       4       5       6       7       8       9       10      11      12      13      14      15 
    ID  |         PAD           |   TimeStamp                   | ST    |  PAD   |   Temp        |       Counter                 

                                        12 data bytes + 4 padding bytes 
                                                        |
    Optimized structure - 12 bytes 

    0       1       2       3       4       5       6       7       8       9       10      11      12      13      14      15 
        TimeStamp           |       Counter                 |       Temp    |       ID  |   ST  |        SAVED Spaces

                                        12 data bytes + 0 padding bytes 

    Memory saved per object = 4 bytes 
    Memory reduction        = 25% 

Expected layout on a conventional STM32F407-compatible ABI with 1-, 2- and 4-byte integer alignment.

5. Expected output
--- Structure Padding and Memory Alignment ---

--- Original Structure ---

Structure Size      : 16 bytes
Structure Alignment : 4 bytes

Member          Offset    Size
device_id       0         1
timestamp       4         4
status          8         1
temperature     10        2
counter         12        4

Actual Data Size    : 12 bytes
Total Padding       : 4 bytes

--- Optimized Structure ---

Structure Size      : 12 bytes
Structure Alignment : 4 bytes

Member          Offset    Size
timestamp       0         4
counter         4         4
temperature     8         2
device_id       10        1
status          11        1

Actual Data Size    : 12 bytes
Total Padding       : 0 bytes

--- Memory Comparison ---

Number of Objects   : 1000
Original Memory     : 16000 bytes
Optimized Memory    : 12000 bytes
Memory Saved        : 4000 bytes
Memory Reduction    : 25.00%

--- Verification ---

Member Value Test   : PASSED
Padding Analysis    : PASSED
Memory Savings Test : PASSED

Structure Analysis Status: COMPLETED

6. Test cases
Operation	                            Expected result
Original structure size	                16 bytes
Optimized structure size	            12 bytes
Original padding	                    4 bytes
Optimized padding	                    0 bytes
Memory saved for 1 object	            4 bytes
Memory saved for 100 objects	        400 bytes
Memory saved for 1000 objects	        4000 bytes
Memory reduction	                    25%
Member value comparison	                Identical

7. Hints
- Calculate structure size:
sizeof(SensorData_t)

- Determine alignment:
_Alignof(SensorData_t)

- Determine member offset:
offsetof(SensorData_t, timestamp)

Include "<stddef.h>"" for "offsetof()"".

- Calculate padding:
padding = structure_size - total_member_size;

- Calculate memory reduction:
reduction = (double)saved / original_size * 100.0;

Protect memory-size multiplication against "SIZE_MAX" overflow and handle zero object counts without dividing by zero.

- Detect structure padding using GCC:
gcc -std=c11 -Wall -Wextra -Wpadded ex124.c -o ex124

8. Practical embedded applications
Application	                        Purpose
Sensor data logging	                Reduce SRAM consumption
RTOS message queues	                Optimize message storage
Communication buffers	            Improve memory utilization
Motor control	                    Optimize configuration structures
Fault logging	                    Store more diagnostic records
STM32 firmware	                    Reduce static RAM requirements

Time complexity: O(1) for structure analysis and memory calculations.
Auxiliary space: O(1).

Implementation assumption: 
    The expected sizes and offsets depend on the compiler and target ABI. Measure actual values rather than hard-coding them. Structure member rearrangement is appropriate for internal data structures, but may break existing binary interfaces or hardware register layouts.

Remember: 
    Arranging members by decreasing alignment requirements often reduces padding without sacrificing natural alignment.
