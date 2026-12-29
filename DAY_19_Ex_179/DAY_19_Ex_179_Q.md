Exercise 179 — Incremental CRC Across Communication Chunks

Objective: 
	Calculate the CRC of fragmented UART or DMA data without storing the entire message.


uint16_t crc = 0xFFFFU;

crc = crc_update(crc, chunk1, length1);
crc = crc_update(crc, chunk2, length2);
crc = crc_update(crc, chunk3, length3);


Explanation: 
	- Retain the CRC state between successive data chunks.