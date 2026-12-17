Exercise 125: Memory Sections and Linker Map Analysis

Concepts: Memory sections, linker map files, symbol tables, Flash and RAM utilization.


1. Objective
Write a C program containing initialized variables, uninitialized buffers, constants and functions. Generate a linker map file and analyze the memory sections occupied by each object.

2. Input
// Initialized data 
uint32_t system_clock = 16000000U;

uint16_t initialized_buffer[4] = {
    100U, 200U, 300U, 400U
};

// Uninitialized data 
uint8_t rx_buffer[128];
uint8_t tx_buffer[256];

static uint32_t error_count;

// Read-only data 
const uint16_t lookup_table[5] = {
    10U, 20U, 30U, 40U, 50U
};

const char firmware_version[] = "V1.0.0";


3. Programming requirements
Implement the following functions:
void Memory_PrintSections(void);

void Memory_PrintObjectSizes(void);

void Memory_PrintAddresses(void);

void Memory_CalculateUsage(void);

void System_Process(void);


Conditions:
- Identify objects belonging to .data, .bss and .rodata.
- Identify executable functions belonging to .text.
- Display object addresses and sizes.
- Calculate total declared object memory requirements.
- Generate and inspect a linker map file.
- Compare declared object sizes with actual executable section sizes.
- Estimate Flash and RAM requirements for embedded deployment.
- Do not use dynamic memory allocation.

4. Embedded memory section layout

                    FLASH                                       SRAM 

        .text (Program instructions)            |-->.data (Initialized variables)
                                                |
        .rodata (Constants and tables)          |   .bss (Zero-initialized buffers)
                                                |
        .data image (Initial variable values)-- |   stack / Heap (Runtime memory)


        - Startup: Copy .data from Flash to SRAM. Initialize .bss to zero.
        - Typical bare-metal STM32 memory organization. 

5. Expected output
--- Memory Sections and Linker Map Analysis ---

Object                  Size       Section
------------------------------------------
system_clock            4 B        .data
initialized_buffer      8 B        .data
rx_buffer               128 B      .bss
tx_buffer               256 B      .bss
error_count             4 B        .bss
lookup_table            10 B       .rodata
firmware_version        7 B        .rodata

--- Declared Object Memory Summary ---

Initialized Data       : 12 bytes
Uninitialized Data     : 388 bytes
Read-Only Data         : 17 bytes

Total Declared Data    : 417 bytes

--- Embedded Memory Estimation ---

Flash Data Requirement : 29 bytes
Static RAM Requirement : 400 bytes

--- Verification ---

Object Size Test          : PASSED
Zero Initialization Test : PASSED
Memory Calculation Test  : PASSED

Memory Analysis Status: COMPLETED


6. Expected memory consumption

    - .data     = 12 bytes 
    - .bss      = 388 bytes 
    - .rodata   = 17 bytes 

    Flash data requirement  = 29 bytes      ( .data + .rodata )
    Static RAM requirement  = 400 bytes     ( .data + .bss )

Object-level estimates exclude executable instructions, alignment gaps, libraries, stack and heap.

7. Hints
- Generate a linker map file:
gcc -std=c11 -O0 -g \
    -Wl,-Map=ex125.map \
    ex125.c -o ex125


- Inspect section sizes:
size ex125

size -A ex125


- Inspect symbols and their sizes:
nm -S --size-sort ex125


- Inspect executable sections:
objdump -h ex125


- Calculate embedded memory requirements:
flash_data = data_size + rodata_size;

static_ram = data_size + bss_size;


8. Linker map analysis tasks
Task	                                Expected observation
Locate system_clock	                    .data
Locate rx_buffer	                    .bss
Locate tx_buffer	                    .bss
Locate error_count	                    Local .bss symbol
Locate lookup_table	                    .rodata
Locate main()	                        .text
Locate System_Process()	                .text
Inspect section addresses	            Section starting addresses
Inspect section sizes	                Actual linker-allocated memory

9. Practical embedded applications
Application	                        Purpose
STM32 linker scripts	            Flash and SRAM allocation
Firmware optimization	            Identify large memory objects
Driver development	                Analyze static buffer consumption
Startup code	                    Verify .data and .bss initialization
Build analysis	                    Detect memory consumption increases
Production firmware	                Verify target memory limits

Implementation assumption: 
    Use GCC C11 and GNU Binutils. Actual section sizes and addresses depend on the compiler, target architecture and linker configuration. Host executable memory usage is not equivalent to STM32 firmware memory usage.

Remember: 
    sizeof() measures individual objects, while the linker map reveals how the complete compiled program is organized in memory.
