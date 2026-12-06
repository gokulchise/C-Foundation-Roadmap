Day 7 — Exercise 61: UART Byte Ring Buffer

Concepts: Byte buffers, FIFO, head and tail indices, bit masking and UART data reception.

1. Objective
Write a C program to implement a UART receive ring buffer that stores incoming bytes and retrieves them in FIFO order without dynamic memory allocation.

Unlike Exercise 60, use only head and tail indices, without a separate count variable.

2. Input
#define RING_BUFFER_SIZE    (8U)
#define RING_BUFFER_MASK    (RING_BUFFER_SIZE - 1U)

typedef struct
{
    uint8_t data[RING_BUFFER_SIZE];
    uint16_t head;
    uint16_t tail;
} RingBuffer_t;

- Simulate receiving the following UART bytes:
uint8_t rx_data[] = {
    0xAA, 0x01, 0x04, 0x10,
    0x20, 0x30, 0x40
};

3. Visual representation

                            Tail 
                             [0] 
                             AA
                Head 
                [7]                     [1]
                 -                      01 
            
        [6]         UART Ring Buffer           [2]  
        40                7/7                   04 
                          FULL 
                          
                [5]                     [3] 
                30                      10 
                
                            [4]
                            20

- Head index = 7 
- Tail index = 0 
- Usable capacity = 7 bytes 
    One array position remains unused to distinguish the full and empty conditions. 
    
- Physical buffer memory:
    [0]     [1]     [2]     [3]     [4]     [5]     [6]     [7]
    AA      01      04      10      20      30      40      - 
    T                                                       H 
    
Logical FIFO order - Hexadecimal:
    AA 01 04 10 20 30 40 


4. Programming requirements
- Implement the following functions:

void RingBufferInit(RingBuffer_t *rb);

uint8_t IsRingBufferEmpty(const RingBuffer_t *rb);

uint8_t IsRingBufferFull(const RingBuffer_t *rb);

uint8_t RingBufferWrite(RingBuffer_t *rb, uint8_t data);

uint8_t RingBufferRead(RingBuffer_t *rb, uint8_t *data);

uint16_t RingBufferAvailable(const RingBuffer_t *rb);

void DisplayRingBuffer(const RingBuffer_t *rb);

Function	            Purpose
RingBufferInit()	    Initialize head and tail
IsRingBufferEmpty()	    Check empty condition
IsRingBufferFull()	    Check full condition
RingBufferWrite()	    Store a received UART byte
RingBufferRead()	    Retrieve the oldest byte
RingBufferAvailable()	Return available byte count
DisplayRingBuffer()	    Display valid bytes in FIFO order

Conditions:
- Do not use malloc() or a separate count variable.
- Use bitwise AND (&) for circular indexing.
- Return 1U on successful read/write; otherwise return 0U.
- Validate NULL pointers and prevent overflow and underflow.
- Reject incoming bytes when the buffer is full.
- Read two bytes, then write 0x50 and 0x60 to demonstrate wraparound.

5. Expected output

Write AA : SUCCESS
Write 01 : SUCCESS
Write 04 : SUCCESS
Write 10 : SUCCESS
Write 20 : SUCCESS
Write 30 : SUCCESS
Write 40 : SUCCESS

Received Buffer:
AA 01 04 10 20 30 40

Available Bytes : 7
Buffer Full     : YES

Write FF : FAILED (Buffer Full)

Read Byte : AA
Read Byte : 01

Write 50 : SUCCESS
Write 60 : SUCCESS

Final Ring Buffer:
04 10 20 30 40 50 60

Head Index      : 1
Tail Index      : 2
Available Bytes : 7
Buffer Empty    : NO
Buffer Full     : YES

6. Hints
- Empty condition:
rb->head == rb->tail

- Full condition:
((rb->head + 1U) & RING_BUFFER_MASK) == rb->tail

- Write a byte after validation:
rb->data[rb->head] = data;
rb->head = (rb->head + 1U) & RING_BUFFER_MASK;

- Read a byte after validation:
*data = rb->data[rb->tail];
rb->tail = (rb->tail + 1U) & RING_BUFFER_MASK;

- Calculate available bytes:
return (rb->head + RING_BUFFER_SIZE - rb->tail)
       & RING_BUFFER_MASK;
       
7. Boundary test cases
Operation	Condition	                Result
Write	    Empty buffer	            Success
Write	    Seven bytes stored	        Failure
Read	    Empty buffer	            Failure
Write	    Head = 7, space available	Head wraps to 0
Read	    Tail = 7, data available	Tail wraps to 0
Available	Full buffer	                7
Available	Empty buffer	            0

8. Key concepts
Parameter	                Description
Physical capacity	        8 bytes
Usable capacity	            7 bytes
Head	                    Next write position
Tail	                    Next read position
Index mask	                0x07
Write complexity	        O(1)
Read complexity	            O(1)
Available count complexity	O(1)

Remember: 
    Bit-mask-based circular indexing works when the buffer size is a power of two, such as 8, 16, 32, 64 or 128.

Practical embedded application: 
    UART RX interrupts, continuous serial communication and asynchronous command processing.

For this exercise, simulate UART reception using sequential function calls. Actual ISR-based implementation requires appropriate atomicity, memory ordering and concurrency considerations.

9. Circular FIFO Queue vs. UART Ring Buffer

Parameter	            Exercise 60	        Exercise 61
Data type	            uint16_t	        uint8_t
Index variables	        Front, rear	        Head, tail
Count variable	        Required	        Not required
Circular indexing   	Modulo %	        Bitwise AND &
Usable capacity	        N	                N − 1
Array size restriction	Any positive size	Power of two
Read/write complexity	O(1)	            O(1)

10. Practical embedded application

            UART Peripheral (Receives serial data) 
                        |
            UART RX Interrupt (RingBufferWrite())
                        |
            UART RX Ring Buffer (AA, 01, 04, 10, 20, 30, 40, -)
                        |
            Main Loop / RTOS Task (RingBufferRead())
                        |
            Protocol Parser (Frame validation and command processing)
            
The ring buffer decouples UART data reception from application-level processing. 

Important: The program demonstrates sequential execution, not actual UART interrupt handling. ISR-based implementation requires appropriate atomicity, memory ordering and concurrency protection. 
Using volatile alone does not guarantee concurrency safety.

Remember: 
    Write using head, read using tail, and always validate the full and empty conditions before accessing memory.

Your task: 
    Write the complete C program implementing all seven ring buffer functions.

