Exercise 225 — Unused-Section Removal and Linker Maps

Objective: 
	Remove unreferenced functions and data using linker garbage collection.
	
gcc -std=c11 -O0 \
    -ffunction-sections -fdata-sections \
    main.c \
    -Wl,--gc-sections,-Map,firmware.map \
    -o exercise


- Actual host executable section-size comparison:
	- Without section removal	=> 2,569 bytes
	- With section removal		=> 2,346 bytes
223 bytes saved (8.7%)
Measured text + data + bss totals in this host example, not actual STM32 Flash usage.

The unused function was confirmed absent from the pruned executable's symbol table.