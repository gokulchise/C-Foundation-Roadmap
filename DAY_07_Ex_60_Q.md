Day 7 — Exercise 60: Circular FIFO Queue

Concepts: Structures, arrays, FIFO, circular indexing, queue overflow and underflow.

1. Objective
Write a C program to implement a fixed-size circular queue using an array and perform Enqueue, Dequeue, Peek and Display operations.

A queue follows the FIFO (First In, First Out) principle.

2. Input
#define QUEUE_SIZE    (5U)

typedef struct
{
    uint16_t data[QUEUE_SIZE];
    uint16_t front;
    uint16_t rear;
    uint16_t count;
} Queue_t;

Perform the following operations:
- Enqueue: 10, 20, 30, 40, 50.
- Attempt to enqueue 60 (overflow).
- Dequeue two elements.
- Enqueue 60 and 70 again.
- Peek and display the final queue.

3. Visual representation

                            [0] 
                            60
                
                [4]                     [1]
                50                      70
                      Circular queue 
                        Count = 5 
                          FULL 
                    
                    [3]             [2]
                    40              30
                    
    Front = 2, Rear = 2, Count = 5 
    
    - Physical array arrangement:
        [0]     [1]     [2]     [3]     [4]
        60      70      30      40      50 
        
    - Logical FIFO order -> Front to Rear:
        30 -> 40 -> 50 -> 60 -> 70 
        
Available array positions are reused through circular indexing. 


4. Programming requirements
- Implement the following functions:                        

void QueueInit(Queue_t *queue);

uint8_t IsQueueEmpty(const Queue_t *queue);

uint8_t IsQueueFull(const Queue_t *queue);

uint8_t Enqueue(Queue_t *queue, uint16_t value);

uint8_t Dequeue(Queue_t *queue, uint16_t *value);

uint8_t Peek(const Queue_t *queue, uint16_t *value);

void DisplayQueue(const Queue_t *queue);                
                
Function	        Purpose
QueueInit()	        Initialize front, rear and count to zero
IsQueueEmpty()	    Check whether the queue is empty
IsQueueFull()	    Check whether the queue is full
Enqueue()	        Insert an element
Dequeue()	        Remove the oldest element
Peek()	            Read the oldest element without removing it
DisplayQueue()	    Display elements in FIFO order

Conditions:
- Do not use dynamic memory allocation.
- Return 1U on successful Enqueue, Dequeue and Peek operations; otherwise return 0U.
- Prevent queue overflow and underflow.
- Validate NULL pointers.
- Do not modify the queue when an operation fails.
- Use modulo (%) for circular indexing.

5. Expected output               
                
Enqueue 10 : SUCCESS
Enqueue 20 : SUCCESS
Enqueue 30 : SUCCESS
Enqueue 40 : SUCCESS
Enqueue 50 : SUCCESS

Queue (Front to Rear):
10 20 30 40 50

Enqueue 60 : FAILED (Queue Overflow)

Dequeue Value : 10
Dequeue Value : 20

Enqueue 60 : SUCCESS
Enqueue 70 : SUCCESS

Peek Value : 30

Final Queue:
30 40 50 60 70

Front Index : 2
Rear Index  : 2
Queue Count : 5
Queue Empty : NO
Queue Full  : YES

6. Boundary test cases

Operation	                Condition	        Expected result
Enqueue	                    Empty queue	        Success
Enqueue	                    Full queue	        Overflow prevented
Dequeue	                    Empty queue	        Underflow prevented
Peek	                    Empty queue	        Failure
Enqueue	                    Rear index = 4	    Wrap around to 0
Dequeue	                    Front index = 4	    Wrap around to 0
Enqueue / Dequeue / Peek	NULL pointer	    Failure

7. Hints
- Enqueue after validation:
queue->data[queue->rear] = value;
queue->rear = (queue->rear + 1U) % QUEUE_SIZE;
queue->count++;                
                
- Dequeue after validation:
*value = queue->data[queue->front];
queue->front = (queue->front + 1U) % QUEUE_SIZE;
queue->count--;
 
- Peek:
*value = queue->data[queue->front];

- Display using circular indexing:
index = (queue->front + i) % QUEUE_SIZE;

8. Key concepts

Parameter	            Description
Principle	            FIFO
Front	                Next element to remove
Rear	                Next insertion position
Empty condition	        count == 0U
Full condition	        count == QUEUE_SIZE
Enqueue complexity	    O(1)
Dequeue complexity	    O(1)
Peek complexity	        O(1)
Display complexity	    O(n)

Practical embedded applications: 
    UART communication, event queues, CAN message buffering, sensor data buffering and task scheduling.

Remember: 
    In this count-based circular queue, front == rear can indicate either a full or empty queue. Use count to distinguish them.

- This exercise assumes sequential execution without concurrent ISR access.

9. Stack vs. Circular Queue
Parameter	            Stack	        Circular queue
Principle	            LIFO	        FIFO
Insertion	            Push	        Enqueue
Removal	                Pop	            Dequeue
Insertion position	    Top	            Rear
Removal position	    Top	            Front
Index tracking	        Count	        Front, rear and count
Insertion complexity	O(1)	        O(1)
Removal complexity	    O(1)	        O(1)
Dynamic allocation	    Not required	Not required

10. Key takeaways

Parameter	            Description
Empty condition	        count == 0U
Full condition	        count == QUEUE_SIZE
Circular indexing	    (index + 1U) % QUEUE_SIZE
Maximum capacity	    5 elements
Array memory	        10 bytes
Structure memory	    Typically 16 bytes
Display complexity	    O(n)

Practical embedded applications: 
    UART receive buffers, CAN message queues, sensor data buffering, event processing and task scheduling.

Remember: 
    When front == rear, the queue can be either full or empty. The count variable distinguishes these two conditions.

This implementation assumes initialized queue objects, valid output pointers separate from the queue storage and sequential execution. ISR or multitasking access requires additional concurrency protection.

Your task: 
    Write the complete C program implementing all seven circular queue functions.
                
               