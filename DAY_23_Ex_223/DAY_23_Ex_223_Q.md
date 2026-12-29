Exercise 223 — Stack Usage and Scratch-Buffer Ownership

Objective: 
	Implement a bounded data-processing function using a caller-provided scratch buffer.
	
bool Transform(
    const uint8_t *input,
    size_t length,
    uint8_t *scratch,
    size_t capacity);


- Actual GCC stack-usage report:
	- LocalBuffer() 	=> 304B 
	- main()			=> 32B 
	- Transform() 		=> 16B

Individual host function stack-usage estimates at -O0, not cumulative worst-case stack consumption.

- Actual output:
	Caller-owned scratch; capacity and result PASS