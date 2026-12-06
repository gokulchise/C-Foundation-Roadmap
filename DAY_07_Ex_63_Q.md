
Day 7 — Exercise 63: Singly Linked List Traversal

Concepts: Structures, self-referential pointers, linked lists, traversal and NULL pointers.

1. Objective
Write a C program to create a singly linked list, traverse its nodes, count the nodes, calculate their sum and search for a particular value without dynamic memory allocation.

2. Input
typedef struct Node
{
    uint16_t data;
    struct Node *next;
} Node_t;

- Create four nodes containing the following values:
Node_t node1 = {10U, NULL};
Node_t node2 = {20U, NULL};
Node_t node3 = {30U, NULL};
Node_t node4 = {40U, NULL};

- Search value:
uint16_t search_value = 30U;

3. Visual representation

    Head 
    |
    Node 1      Node 2      Node 3      Node 4 
    10          20          30          40     
    data -----> data -----> data -----> data -----> NULL 
          next        next        next        next
          
Each node contains data and a pointer to the next node. 
The last node points to NULL.

Each node contains two members:
- data — Stores the actual value.
- next — Stores the address of the next node.

                    Node_t 
                        |
        uint16_t data       Node *next 
            10              &node2 
            |               |
        Actual valud        Next node address 

- Node count = 4 
- Sum = 100 
- Search 30 = Found 

4. Programming requirements
- Implement the following functions:

void DisplayList(const Node_t *head);

uint16_t CountNodes(const Node_t *head);

uint32_t SumNodes(const Node_t *head);

uint8_t SearchNode(const Node_t *head,
                   uint16_t value);
                   
Function	    Purpose
DisplayList()	Display all node values
CountNodes()	Return the total number of nodes
SumNodes()	    Return the sum of all node values
SearchNode()	Return 1 if the value exists; otherwise 0

Conditions:
- Do not use malloc() or free().
- Connect nodes using pointers.
- Traverse using a while loop.
- Stop traversal when the current pointer becomes NULL.
- Do not modify node contents during traversal.
- Handle an empty linked list safely.
- Assume a valid, acyclic linked list.

5. Expected output

Singly Linked List:
10 -> 20 -> 30 -> 40 -> NULL

Total Nodes : 4
Sum of Nodes: 100

Search Value : 30
Search Status: FOUND

Search Value : 50
Search Status: NOT FOUND


6. Hints
- Connect the nodes:
node1.next = &node2;
node2.next = &node3;
node3.next = &node4;
node4.next = NULL;

Node_t *head = &node1;

- Traverse the linked list:
const Node_t *current = head;

while (current != NULL)
{
    // Process current node 

    current = current->next;
}

- Calculate the sum:
sum += current->data;

- Search for a value:
if (current->data == value)
{
    return 1U;
}

7. Boundary test cases
Condition	                Expected result
Empty list	                Count = 0, Sum = 0
Single node containing 10	Count = 1, Sum = 10
Search for 10	            Found
Search for 40	            Found
Search for 50	            Not found
Search in empty list	    Not found

8. Key concepts
Parameter	            Description
Head	                Pointer to the first node
Next	                Pointer to the next node
Last node	            next == NULL
Traversal complexity	O(n)
Search complexity	    O(n) worst case
Auxiliary space	        O(1)
Dynamic allocation	    Not required

9. Array vs. Singly Linked List
Parameter	                Array	        Singly linked list
Memory arrangement	        Contiguous	    Not necessarily contiguous
Element access	            Index-based	    Pointer-based
Random access	            O(1)	        O(n)
Sequential traversal	    O(n)	        O(n)
Additional pointer memory	Not required	Required for each node
Dynamic allocation	        Optional	    Optional

Practical embedded applications: 
    RTOS task lists, event management, message queues, free-block lists and peripheral device management.

Remember: 
    Unlike arrays, linked list nodes do not need to occupy consecutive memory locations.

Your task: 
    Write the complete C program implementing all four linked list functions.

