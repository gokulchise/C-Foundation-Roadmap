Exercise 185 — Delimiter Stream Collector and Resynchronization

Objective: 
	Collect incoming UART bytes into bounded frames and recover after noise or buffer overflow.


Explanation: 
	- Ignore bytes before the first delimiter. 
	- If a frame exceeds capacity, discard it and resume collection at the next delimiter.