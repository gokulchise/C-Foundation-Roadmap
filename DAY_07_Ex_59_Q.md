Day 7 — Exercise 59: Stack Using Fixed Array

Concepts: Structures, arrays, pointers, LIFO, stack overflow and stack underflow.

1. Objective
Write a C program to implement a fixed-size stack using an array and perform Push, Pop, Peek and Display operations.

A stack follows the LIFO (Last In, First Out) principle.

2. Input:

#define STACK_SIZE    (5U)

typedef struct
{
    uint16_t data[STACK_SIZE];
    uint16_t count;
} Stack_t;

- Push the following values sequentially:
10, 20, 30, 40, 50

    Initial stack       Push 40         Pop 40 
        -                   -               - 
        -                   40              - 
        30                  30              30
        20          ->      20      ->      20 
        10                  10              10 
    Count = 3           Count = 4       Count = 3 
    
Push and pop operate at the same end of the stack. 

3. Programming requirements
- Implement the following functions:

void StackInit(Stack_t *stack);

uint8_t IsStackEmpty(const Stack_t *stack);

uint8_t IsStackFull(const Stack_t *stack);

uint8_t Push(Stack_t *stack, uint16_t value);

uint8_t Pop(Stack_t *stack, uint16_t *value);

uint8_t Peek(const Stack_t *stack, uint16_t *value);

void DisplayStack(const Stack_t *stack);
        
Function	        Purpose
StackInit()	        Initialize stack count to zero
IsStackEmpty()	    Check whether the stack is empty
IsStackFull()	    Check whether the stack is full
Push()	            Insert an element at the top
Pop()	            Remove and return the top element
Peek()	            Read the top element without removing it
DisplayStack()	    Display elements from top to bottom

Conditions:
- Do not use dynamic memory allocation.
- Return 1U for successful Push, Pop and Peek operations; otherwise return 0U.
- Prevent stack overflow and underflow.
- Validate NULL pointers in every function. Status-returning functions return zero for NULL inputs.
- Do not modify the stack when an operation fails.
- Use count to track the number of stored elements.

4. Expected output

Push 10 : SUCCESS
Push 20 : SUCCESS
Push 30 : SUCCESS
Push 40 : SUCCESS
Push 50 : SUCCESS

Stack (Top to Bottom):
50 40 30 20 10

Push 60 : FAILED (Stack Overflow)

Peek Value : 50
Pop Value  : 50
Pop Value  : 40

Remaining Stack:
30 20 10

Stack Count : 3
Stack Empty : NO
Stack Full  : NO

5. Boundary test cases

Operation	        Condition	        Expected result
Push	            Empty stack	        Success
Push	            Full stack	        Overflow
Pop	                Non-empty stack	    Success
Pop	                Empty stack	        Underflow
Peek	            Non-empty stack	    Return top value
Peek	            Empty stack	        Failure
Push / Pop / Peek	NULL stack pointer	Failure

6. Hints
- Initialize stack:
stack->count = 0U;

- Check empty and full conditions:
stack->count == 0U
stack->count == STACK_SIZE

- Push an element after validation:
stack->data[stack->count] = value;
stack->count++;

- Pop an element after validation:
stack->count--;
*value = stack->data[stack->count];

- Peek at the top element:
*value = stack->data[stack->count - 1U];

7. Key concepts

Parameter	            Description
Principle	            LIFO
Maximum capacity	    5 elements
Array memory	        10 bytes
Push complexity	        O(1)
Pop complexity  	    O(1)
Peek complexity	        O(1)
Display complexity	    O(n)

Practical embedded applications: 
    Command history, nested state management, expression evaluation and protocol parsing.

Remember: 
    Always check whether the stack is full before Push and empty before Pop or Peek.

Your task: 
    Write the complete C program implementing all seven stack functions.
