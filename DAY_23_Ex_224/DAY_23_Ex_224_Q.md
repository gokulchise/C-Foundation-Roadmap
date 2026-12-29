Exercise 224 — ELF Sections and Memory-Size Inspection

Objective: 
	Understand where initialized, uninitialized and constant global variables are placed.
	
uint32_t initialized = 123U;

uint32_t zero_buffer[64];

const uint32_t lookup[4] = {1, 2, 3, 4};


- Actual symbol inspection:
Variable		Section type	Size
initialized		.data			4 bytes
zero_buffer		.bss			256 bytes
lookup			Read-only data	16 bytes

- Inspection commands:
size exercise
nm -S exercise
readelf -SW exercise


These tools are particularly useful for analyzing firmware Flash and RAM consumption.