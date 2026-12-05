Day 5 — Exercise 44: Register Snapshot and Changed Flags

Concepts: XOR, AND, NOT and bit masking.

1. Objective
Compare two register snapshots and identify changed, unchanged, newly activated and cleared flags.

2. Input
    uint8_t previous_status = 0x35U;
    uint8_t current_status  = 0x6AU;

Register definition
Bit	    Flag	            Mask
B0	    READY	            0x01
B1	    RUNNING	            0x02
B2	    OVERCURRENT	        0x04
B3	    OVERTEMPERATURE	    0x08
B4	    UNDERVOLTAGE	    0x10
B5	    COMM_OK	            0x20
B6	    OVERLOAD	        0x40
B7	    RESERVED	        0x80

    B7      B6      B5      B4      B3      B2      B1      B0 
Previous - 0x35 
    0       0       1       1       0       1       0       1 
Current - 0x6A 
    0       1       1       0       1       0       1       0 
Bit transitions
    0->0    0->1    1->1    1->0    0->1    1->0    0->1    1->0 
  
    
3. Programming requirements
Implement the following functions:

Function	                Purpose
GetChangedFlags()	        Detect changed bits
GetRisingFlags()	        Detect 0 → 1 transitions
GetFallingFlags()	        Detect 1 → 0 transitions
GetUnchangedFlags()	        Detect unchanged bits
GetUnchangedActiveFlags()	Detect 1 → 1 states
GetUnchangedInactiveFlags()	Detect 0 → 0 states
GetNewFaults()	            Detect newly activated faults
GetClearedFaults()	        Detect recently cleared faults

Conditions: Use bitwise operators, macros and uint8_t. Do not use loops for calculating transition masks.

4. Expected output

Previous Status          : 0x35
Current Status           : 0x6A

Changed Flags            : 0x5F
Rising Flags             : 0x4A
Falling Flags            : 0x15

Unchanged Flags          : 0xA0
Unchanged Active Flags   : 0x20
Unchanged Inactive Flags : 0x80

New Faults               : 0x48
Cleared Faults           : 0x14

New Fault Events:
Overtemperature Fault Detected
Motor Overload Fault Detected

Cleared Fault Events:
Overcurrent Fault Cleared
Undervoltage Fault Cleared

5. Hints

changed = previous ^ current;

rising = changed & current;

falling = changed & previous;

unchanged = (uint8_t)~changed;

Combined fault mask:
    #define FAULT_MASK    (0x5CU)
    
Task: Write the complete C program implementing all eight functions.  
