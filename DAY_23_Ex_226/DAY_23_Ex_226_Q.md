Exercise 226 — Capstone: Optimization-Equivalent Telemetry Codec

Objective: 
	Develop a portable binary telemetry encoder and decoder that produces identical results across compiler optimization levels.

Project structure:
ex226/
├── codec.h
├── codec.c
├── main.c
├── check.h
├── README.md
└── evidence/


- Public APIs:
bool Encode(uint8_t id,
            uint16_t value,
            uint8_t *out,
            size_t capacity);

bool Decode(const uint8_t *input,
            size_t length,
            uint8_t *id,
            uint16_t *value);


- Generated telemetry frame:
	Header 		Sensor ID 		Value H 	Value L 	CheckSum 
	  AA 			02 			  0D 		  AC 		  09 
Sensor ID = 2; measurement = 3500; checksum = XOR of the first four bytes.

- Actual output:
AA 02 0D AC 09
65536 round trips and invalid input PASS


Optimization level			Verification
-O0							PASSED
-O2							PASSED
-Os							PASSED
Identical program outputs	PASSED

All 65,536 possible 16-bit measurements were tested at each of the three optimization levels.