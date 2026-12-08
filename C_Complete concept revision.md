Day 1 — C Fundamentals
Exercise	Topic
01	Sum of two integers
02	Arithmetic operators
03	Arithmetic prediction and precedence
04	Even or odd
05	Larger of two numbers
06	Largest of three numbers
07	Sum from 1 to N
08	Factorial with range checking
09	Multiplication table
10	Count decimal digits

Practical assessment: Implement an integer calculator with input validation, division-by-zero protection and overflow awareness.

Day 2 — Operators and Control Flow
Exercise	Topic
11	Operator precedence prediction
12	Relational and logical expressions
13	Logical NOT
14	Temperature, voltage and fault status
15	Logical operators and short-circuit evaluation
16	Increment and decrement
17	Battery voltage classification
18	Switch-case operating mode
19	Sensor status switch
20	While loop
21	Count hot temperature samples
22	Sum and average using for loop
23	Do-while menu and break search

Practical assessment: Develop a battery monitoring application with NORMAL, LOW, CRITICAL and FAULT conditions.

Day 3 — Functions and Sensor Driver Interfaces
Exercise	Topic
24	Sensor driver interface using function pointers
25	Multiple sensor drivers
26	Sensor driver error handling

Practical assessment: Implement temperature, humidity and light sensor drivers using a common function pointer interface.

Day 4 — Pointers, Structures and Modular Drivers
Exercise	Topic
27	Function pointers with context
28	Context pointers for separate driver instances
29	Callback validation
30	Driver initialization state
31	Driver operation table
32	Callback-based event notification
33	Structure-based sensor data
34	Array of structures
35	Nested structures
36	Modular driver design

Practical assessment: Create a reusable driver supporting three independent sensor instances with initialization, reading, callbacks and error handling.

Day 5 — Bit Manipulation and Register Management
Exercise	Topic
37	GPIO bit manipulation
38	Multi-bit register fields
39	Peripheral status register and fault management
40	Bit counting and parity
41	Bit rotation
42	Nibble packing and unpacking
43	Endianness and serialization
44	Register snapshots
45	ADC fixed-point scaling
46	Safe control-register update

Practical assessment: Implement a simulated 32-bit peripheral register driver that preserves unrelated bits and validates every bit position and field value.

Day 6 — Arrays, Strings and Byte Buffers
Exercise	Topic
47	Array minimum and maximum
48	Moving average filter
49	Array reversal
50	Pointer-based array traversal
51	Bounded string length
52	Safe string copy
53	String command comparison
54	memcpy() versus memmove()
55	memset() and byte initialization
56	Bounded binary frame builder

Practical assessment: Create a sensor data processing module that filters ADC samples and generates bounded binary communication packets.

Day 7 — Memory Management and Data Structures
Exercise	Topic
57	Storage duration and scope
58	Dynamic allocation and cleanup
59	Stack using fixed array
60	Circular FIFO queue
61	UART byte ring buffer
62	Fixed block memory pool
63	Singly linked list traversal
64	Structure layout and serialization
65	Const pointers and ownership
66	Volatile and register access

Practical assessment: Implement a 32-byte UART ring buffer supporting insertion, removal, overflow detection and index wraparound.

Day 8 — Algorithms and Numerical Techniques
Exercise	Topic
67	Linear search
68	Binary search
69	Bubble sort
70	Selection sort
71	Insertion sort
72	Median of three samples
73	Histogram and frequency counting
74	Lookup table interpolation
75	Saturating arithmetic
76	Integer fixed-point low-pass filter

Practical assessment: Develop a sensor signal processing module using median filtering, fixed-point low-pass filtering and lookup table interpolation.

Day 9 — Embedded Control and Communication
Exercise	Topic
77	Nonblocking Tick Scheduler
78	Button Debouncing
79	Finite State Machine
80	Event Dispatcher
81	UART Line Parser
82	Binary Packet Parser
83	Checksum Validation
84	CRC-8 Packet Integrity
85	I2C Retry and Error Propagation
86	Timeout-Driven Communication State

Practical assessment: Implement a nonblocking communication controller with packet parsing, CRC validation, retry handling and timeout detection.

Day 10 — Integrated Firmware Architecture
Exercise	Topic
87	Modular GPIO Driver Interface
88	Mock Sensor Driver and Unit Tests
89	Cooperative Task Scheduler
90	Hysteresis Controller
91	Fault Latch and Explicit Recovery
92	Watchdog Health Supervision
93	Configuration Record and Validation
94	Diagnostic Event Log
95	Integrated UART Command Controller
96	Sensor-to-Actuator Firmware Simulation

Practical assessment: Rebuild Exercise 96 independently using separate .c and .h files rather than a single source file.
