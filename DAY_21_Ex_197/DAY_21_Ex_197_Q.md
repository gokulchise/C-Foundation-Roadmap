Exercise 197 — Public Interfaces and Separate Compilation

Objective: 
	Develop a reusable 12-bit ADC-to-millivolt conversion module with a public interface and private implementation.


bool Sensor_ToMillivolts(uint16_t raw, uint16_t *mv);


Explanation: 
	Declare public functions in the header and keep private helper functions static inside the implementation file.