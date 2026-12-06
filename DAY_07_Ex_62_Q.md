Day 7 — Exercise 62: Fixed Block Memory Pool

Concepts: Static memory allocation, structures, pointers, memory pools and allocation tracking.

1. Objective
Write a C program to implement a fixed-size memory pool that allocates and releases memory blocks without using malloc() or free().

2. Input
#define BLOCK_COUNT    (4U)
#define BLOCK_SIZE     (8U)

typedef struct
{
    uint8_t blocks[BLOCK_COUNT][BLOCK_SIZE];
    uint8_t used[BLOCK_COUNT];
} MemoryPool_t;

The memory pool contains four blocks, each capable of storing eight bytes.

- Step 1 = Initialize memory pool:

    Block 0         Block 1         Block 2         Block 3 
    
    Free            Free            Free            Free
    8 bytes         8 bytes         8 bytes         8 bytes
    
    used[0] = 0     used[1] = 0     used[2] = 0     used[3] = 0
    
- Step 2 = Allocate three blocks:

    Block 0         Block 1         Block 2         Block 3 
    
    Used            Used            Used            Used
    8 bytes         8 bytes         8 bytes         8 bytes
    
    used[0] = 1     used[1] = 1     used[2] = 1     used[3] = 1    

- Step 3 = Release block 1: 

    Block 0         Block 1         Block 2         Block 3 
    
    Used            Free            Used            Free
    8 bytes         8 bytes         8 bytes         8 bytes
    
    used[0] = 1     used[1] = 0     used[2] = 1     used[3] = 0  
    
- Step 4 = Reallocate block 1: 
    
    Block 0         Block 1         Block 2         Block 3 
    
    Used            Used            Used            Free
    8 bytes         8 bytes         8 bytes         8 bytes
    
    used[0] = 1     used[1] = 1     used[2] = 1     used[3] = 0      

Released memory blocks can be reused without dynamic heap allocation. 

3. Programming requirements
- Implement the following functions:

void MemoryPoolInit(MemoryPool_t *pool);

uint8_t *MemoryPoolAllocate(MemoryPool_t *pool);

uint8_t MemoryPoolFree(MemoryPool_t *pool,
                       uint8_t *ptr);

uint8_t MemoryPoolAvailable(const MemoryPool_t *pool);

void DisplayMemoryPool(const MemoryPool_t *pool);

Function	            Purpose
MemoryPoolInit()	    Mark all blocks as available
MemoryPoolAllocate()	Allocate the first available block and return its address
MemoryPoolFree()	    Release an allocated block
MemoryPoolAvailable()	Return the number of free blocks
DisplayMemoryPool()	    Display each block's allocation status

Conditions:
- Do not use dynamic memory allocation.
- Return NULL when allocation fails.
- Return 1U for successful release; otherwise return 0U.
- Validate NULL pointers and reject invalid block addresses.
- Prevent double-free before a block is reallocated.
- Reuse released blocks.
- Allocate only complete eight-byte blocks.

4. Expected output

Memory Pool Initialized

Block 0 : FREE
Block 1 : FREE
Block 2 : FREE
Block 3 : FREE

Available Blocks : 4

Allocation 1 : SUCCESS
Allocation 2 : SUCCESS
Allocation 3 : SUCCESS
Allocation 4 : SUCCESS
Allocation 5 : FAILED (Pool Full)

Available Blocks : 0

Release Block 1 : SUCCESS
Release Block 1 : FAILED (Double Free)

Available Blocks : 1

Reallocation : SUCCESS
Reused Block : 1

Final Memory Pool:

Block 0 : USED
Block 1 : USED
Block 2 : USED
Block 3 : USED

Available Blocks : 0

5. Hints
- Initialize allocation flags:
memset(pool->used, 0, sizeof(pool->used));

- Allocate the first available block:
if (pool->used[i] == 0U)
{
    pool->used[i] = 1U;

    return pool->blocks[i];
}

- Identify and release a valid block:
if (ptr == pool->blocks[i])
{
    if (pool->used[i] == 0U)
    {
        return 0U;
    }

    pool->used[i] = 0U;

    return 1U;
}

- Count available blocks:
if (pool->used[i] == 0U)
{
    available++;
}

6. Boundary test cases

Operation	Condition	                Expected result
Allocate	Free block available	    Valid pointer
Allocate	Pool full	                NULL
Free	    Allocated block	            Success
Free	    Already released block	    Failure
Free	    External memory address	    Failure
Free	    Address inside a block	    Failure
Free	    NULL pointer	            Failure
Reallocate	Released block available	Success

7. Key concepts
Parameter	                            Description
Block count	                            4
Individual block size	                8 bytes
Total usable memory	                    32 bytes
Allocation tracking memory	            4 bytes
Total structure size	                36 bytes
Allocation complexity	                O(n)
Release complexity	                    O(n)
Dynamic heap allocation	                Not required
External fragmentation within pool	    None

8. malloc() vs. Fixed Block Memory Pool

Parameter	            malloc()	                Fixed block pool

Allocation size	        Variable	                Fixed
Memory source	        Dynamic allocation region	Preallocated buffer
External fragmentation	Possible	                None within pool
Internal fragmentation	Possible	                Possible
Execution latency	    Allocator-dependent	        Bounded
Memory capacity	        Allocator-dependent	        Fixed
Real-time suitability	Allocator-dependent	        Generally better for bounded allocations

Practical embedded applications: 
    UART packet storage, CAN message buffers, RTOS message pools, sensor data buffers and deterministic memory management.

Remember: 
    Fixed block memory pools provide bounded memory usage and predictable allocation limits. Released pointers must not be reused by their previous owners.
    Allocate → Validate → Use → Release → Set pointer to NULL.
    
This exercise uses a first-available-block allocation strategy with sequential execution and byte-oriented storage.


Important: 
    This implementation is intended for sequential execution and byte-oriented storage. Allocated blocks are not automatically cleared. Double-free detection works before reallocation, but cannot distinguish a stale pointer from a new owner of the same block. Shared ISR or RTOS access requires synchronization.

Your task: 
    Write the complete C program implementing all five memory pool functions.
View complete C program
