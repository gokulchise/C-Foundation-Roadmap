Exercise 221 — Volatile Accesses and Register Snapshots

Objective: 
	Compare repeated volatile register access with a single register snapshot.
	
uint32_t snapshot = reg;

uint32_t low  = snapshot & 0x0FU;
uint32_t high = (snapshot >> 4U) & 0x0FU;


- Repeated register access	=> 	2 reads
- Register snapshot			=>	1 read

The read counts were confirmed by inspecting the generated -O2 assembly.

- Actual output:
	Snapshot nibble sum=15


- Application: 
	STM32 status registers, ADC results and peripheral flag extraction.