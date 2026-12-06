
#include <stdio.h>
#include <stdint.h>

#define QUEUE_SIZE    (5U)

/* Queue structure */
typedef struct
{
    uint16_t data[QUEUE_SIZE];
    uint16_t front;
    uint16_t rear;
    uint16_t count;
} Queue_t;

/* Initialize queue */
void QueueInit(Queue_t *queue)
{
    if (queue != NULL)
    {
        queue->front = 0U;
        queue->rear  = 0U;
        queue->count = 0U;
    }
}

/* Check whether queue is empty */
uint8_t IsQueueEmpty(const Queue_t *queue)
{
    if (queue == NULL)
    {
        return 0U;
    }

    return (queue->count == 0U) ? 1U : 0U;
}

/* Check whether queue is full */
uint8_t IsQueueFull(const Queue_t *queue)
{
    if (queue == NULL)
    {
        return 0U;
    }

    return (queue->count >= QUEUE_SIZE) ? 1U : 0U;
}

/* Insert an element into the queue */
uint8_t Enqueue(Queue_t *queue, uint16_t value)
{
    if ((queue == NULL) ||
        IsQueueFull(queue) ||
        (queue->rear >= QUEUE_SIZE))
    {
        return 0U;
    }

    queue->data[queue->rear] = value;

    queue->rear = (queue->rear + 1U) % QUEUE_SIZE;

    queue->count++;

    return 1U;
}

/* Remove the oldest element */
uint8_t Dequeue(Queue_t *queue, uint16_t *value)
{
    if ((queue == NULL) ||
        (value == NULL) ||
        IsQueueEmpty(queue) ||
        (queue->front >= QUEUE_SIZE) ||
        (queue->count > QUEUE_SIZE))
    {
        return 0U;
    }

    *value = queue->data[queue->front];

    queue->front = (queue->front + 1U) % QUEUE_SIZE;

    queue->count--;

    return 1U;
}

/* Read the oldest element without removing it */
uint8_t Peek(const Queue_t *queue, uint16_t *value)
{
    if ((queue == NULL) ||
        (value == NULL) ||
        IsQueueEmpty(queue) ||
        (queue->front >= QUEUE_SIZE) ||
        (queue->count > QUEUE_SIZE))
    {
        return 0U;
    }

    *value = queue->data[queue->front];

    return 1U;
}

/* Display queue elements in FIFO order */
void DisplayQueue(const Queue_t *queue)
{
    uint16_t index = 0U;

    if ((queue == NULL) ||
        (queue->front >= QUEUE_SIZE) ||
        (queue->count > QUEUE_SIZE))
    {
        return;
    }

    if (IsQueueEmpty(queue))
    {
        printf("Queue is Empty\n");
        return;
    }

    for (uint16_t i = 0U; i < queue->count; i++)
    {
        index = (queue->front + i) % QUEUE_SIZE;

        printf("%u ", (unsigned int)queue->data[index]);
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    Queue_t queue;
    uint16_t value = 0U;

    QueueInit(&queue);

    /* Enqueue five elements */
    for (uint16_t i = 10U; i <= 50U; i += 10U)
    {
        printf("Enqueue %u : %s\n",
               (unsigned int)i,
               Enqueue(&queue, i) ? "SUCCESS" : "FAILED");
    }

    printf("\nQueue (Front to Rear):\n");
    DisplayQueue(&queue);

    /* Test queue overflow */
    if (Enqueue(&queue, 60U) == 0U)
    {
        printf("\nEnqueue 60 : FAILED (Queue Overflow)\n");
    }

    /* Remove two elements */
    if (Dequeue(&queue, &value))
    {
        printf("\nDequeue Value : %u\n",
               (unsigned int)value);
    }

    if (Dequeue(&queue, &value))
    {
        printf("Dequeue Value : %u\n",
               (unsigned int)value);
    }

    /* Insert new elements into reused positions */
    printf("\nEnqueue 60 : %s\n",
           Enqueue(&queue, 60U) ? "SUCCESS" : "FAILED");

    printf("Enqueue 70 : %s\n",
           Enqueue(&queue, 70U) ? "SUCCESS" : "FAILED");

    /* Read the oldest element */
    if (Peek(&queue, &value))
    {
        printf("\nPeek Value : %u\n",
               (unsigned int)value);
    }

    printf("\nFinal Queue:\n");
    DisplayQueue(&queue);

    printf("\nFront Index : %u\n",
           (unsigned int)queue.front);

    printf("Rear Index  : %u\n",
           (unsigned int)queue.rear);

    printf("Queue Count : %u\n",
           (unsigned int)queue.count);

    printf("Queue Empty : %s\n",
           IsQueueEmpty(&queue) ? "YES" : "NO");

    printf("Queue Full  : %s\n",
           IsQueueFull(&queue) ? "YES" : "NO");

    return 0;
}


