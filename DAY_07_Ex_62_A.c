
#include <stdio.h>
#include <stdint.h>
#include <string.h>

#define BLOCK_COUNT    (4U)
#define BLOCK_SIZE     (8U)

/* Memory pool structure */
typedef struct
{
    uint8_t blocks[BLOCK_COUNT][BLOCK_SIZE];
    uint8_t used[BLOCK_COUNT];
} MemoryPool_t;

/* Initialize memory pool */
void MemoryPoolInit(MemoryPool_t *pool)
{
    if (pool != NULL)
    {
        memset(pool->used, 0, sizeof(pool->used));
    }
}

/* Allocate the first available memory block */
uint8_t *MemoryPoolAllocate(MemoryPool_t *pool)
{
    if (pool == NULL)
    {
        return NULL;
    }

    for (uint8_t i = 0U; i < BLOCK_COUNT; i++)
    {
        if (pool->used[i] == 0U)
        {
            pool->used[i] = 1U;

            return pool->blocks[i];
        }
    }

    return NULL;
}

/* Release an allocated memory block */
uint8_t MemoryPoolFree(MemoryPool_t *pool,
                       uint8_t *ptr)
{
    if ((pool == NULL) || (ptr == NULL))
    {
        return 0U;
    }

    for (uint8_t i = 0U; i < BLOCK_COUNT; i++)
    {
        if (ptr == pool->blocks[i])
        {
            /* Prevent double-free */
            if (pool->used[i] == 0U)
            {
                return 0U;
            }

            pool->used[i] = 0U;

            return 1U;
        }
    }

    /* Invalid block address */
    return 0U;
}

/* Calculate the number of available blocks */
uint8_t MemoryPoolAvailable(const MemoryPool_t *pool)
{
    uint8_t available = 0U;

    if (pool == NULL)
    {
        return 0U;
    }

    for (uint8_t i = 0U; i < BLOCK_COUNT; i++)
    {
        if (pool->used[i] == 0U)
        {
            available++;
        }
    }

    return available;
}

/* Display memory pool allocation status */
void DisplayMemoryPool(const MemoryPool_t *pool)
{
    if (pool == NULL)
    {
        return;
    }

    for (uint8_t i = 0U; i < BLOCK_COUNT; i++)
    {
        printf("Block %u : %s\n",
               (unsigned int)i,
               pool->used[i] ? "USED" : "FREE");
    }
}

/* Main function */
int main(void)
{
    MemoryPool_t pool;

    uint8_t *ptr[BLOCK_COUNT] = {NULL};
    uint8_t *extra_ptr = NULL;
    uint8_t *new_ptr = NULL;

    MemoryPoolInit(&pool);

    printf("Memory Pool Initialized\n\n");

    DisplayMemoryPool(&pool);

    printf("\nAvailable Blocks : %u\n",
           (unsigned int)MemoryPoolAvailable(&pool));

    /* Allocate all four memory blocks */
    printf("\n");

    for (uint8_t i = 0U; i < BLOCK_COUNT; i++)
    {
        ptr[i] = MemoryPoolAllocate(&pool);

        printf("Allocation %u : %s\n",
               (unsigned int)(i + 1U),
               (ptr[i] != NULL) ? "SUCCESS" : "FAILED");
    }

    /* Attempt allocation when the pool is full */
    extra_ptr = MemoryPoolAllocate(&pool);

    if (extra_ptr == NULL)
    {
        printf("Allocation 5 : FAILED (Pool Full)\n");
    }

    printf("\nAvailable Blocks : %u\n",
           (unsigned int)MemoryPoolAvailable(&pool));

    /* Release block 1 */
    if (MemoryPoolFree(&pool, ptr[1]))
    {
        printf("\nRelease Block 1 : SUCCESS\n");
    }

    /* Intentionally test double-free prevention */
    if (MemoryPoolFree(&pool, ptr[1]) == 0U)
    {
        printf("Release Block 1 : FAILED (Double Free)\n");
    }

    ptr[1] = NULL;

    printf("\nAvailable Blocks : %u\n",
           (unsigned int)MemoryPoolAvailable(&pool));

    /* Reallocate the released block */
    new_ptr = MemoryPoolAllocate(&pool);

    if (new_ptr != NULL)
    {
        printf("\nReallocation : SUCCESS\n");

        if (new_ptr == pool.blocks[1])
        {
            printf("Reused Block : 1\n");
        }

        ptr[1] = new_ptr;
    }

    printf("\nFinal Memory Pool:\n\n");

    DisplayMemoryPool(&pool);

    printf("\nAvailable Blocks : %u\n",
           (unsigned int)MemoryPoolAvailable(&pool));

    return 0;
}



