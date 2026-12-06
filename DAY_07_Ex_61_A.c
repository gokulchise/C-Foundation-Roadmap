
#include <stdio.h>
#include <stdint.h>

#define RING_BUFFER_SIZE    (8U)
#define RING_BUFFER_MASK    (RING_BUFFER_SIZE - 1U)

/* Ring buffer structure */
typedef struct
{
    uint8_t data[RING_BUFFER_SIZE];
    uint16_t head;
    uint16_t tail;
} RingBuffer_t;

/* Initialize ring buffer */
void RingBufferInit(RingBuffer_t *rb)
{
    if (rb != NULL)
    {
        rb->head = 0U;
        rb->tail = 0U;
    }
}

/* Check whether ring buffer is empty */
uint8_t IsRingBufferEmpty(const RingBuffer_t *rb)
{
    if (rb == NULL)
    {
        return 0U;
    }

    return (rb->head == rb->tail) ? 1U : 0U;
}

/* Check whether ring buffer is full */
uint8_t IsRingBufferFull(const RingBuffer_t *rb)
{
    if (rb == NULL)
    {
        return 0U;
    }

    return (((rb->head + 1U) & RING_BUFFER_MASK)
            == rb->tail) ? 1U : 0U;
}

/* Write a byte into the ring buffer */
uint8_t RingBufferWrite(RingBuffer_t *rb, uint8_t data)
{
    if ((rb == NULL) ||
        (rb->head >= RING_BUFFER_SIZE) ||
        (rb->tail >= RING_BUFFER_SIZE) ||
        IsRingBufferFull(rb))
    {
        return 0U;
    }

    rb->data[rb->head] = data;

    rb->head = (rb->head + 1U) & RING_BUFFER_MASK;

    return 1U;
}

/* Read the oldest byte from the ring buffer */
uint8_t RingBufferRead(RingBuffer_t *rb, uint8_t *data)
{
    if ((rb == NULL) ||
        (data == NULL) ||
        (rb->head >= RING_BUFFER_SIZE) ||
        (rb->tail >= RING_BUFFER_SIZE) ||
        IsRingBufferEmpty(rb))
    {
        return 0U;
    }

    *data = rb->data[rb->tail];

    rb->tail = (rb->tail + 1U) & RING_BUFFER_MASK;

    return 1U;
}

/* Calculate the number of available bytes */
uint16_t RingBufferAvailable(const RingBuffer_t *rb)
{
    if ((rb == NULL) ||
        (rb->head >= RING_BUFFER_SIZE) ||
        (rb->tail >= RING_BUFFER_SIZE))
    {
        return 0U;
    }

    return (rb->head + RING_BUFFER_SIZE - rb->tail)
           & RING_BUFFER_MASK;
}

/* Display valid bytes in FIFO order */
void DisplayRingBuffer(const RingBuffer_t *rb)
{
    uint16_t index;

    if ((rb == NULL) ||
        (rb->head >= RING_BUFFER_SIZE) ||
        (rb->tail >= RING_BUFFER_SIZE))
    {
        return;
    }

    if (IsRingBufferEmpty(rb))
    {
        printf("Ring Buffer is Empty\n");
        return;
    }

    index = rb->tail;

    while (index != rb->head)
    {
        printf("%02X ", (unsigned int)rb->data[index]);

        index = (index + 1U) & RING_BUFFER_MASK;
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    RingBuffer_t rb;

    uint8_t received_byte = 0U;

    uint8_t rx_data[] = {
        0xAAU, 0x01U, 0x04U, 0x10U,
        0x20U, 0x30U, 0x40U
    };

    RingBufferInit(&rb);

    /* Simulate receiving UART bytes */
    for (uint16_t i = 0U; i < sizeof(rx_data); i++)
    {
        printf("Write %02X : %s\n",
               (unsigned int)rx_data[i],
               RingBufferWrite(&rb, rx_data[i])
               ? "SUCCESS" : "FAILED");
    }

    printf("\nReceived Buffer:\n");
    DisplayRingBuffer(&rb);

    printf("\nAvailable Bytes : %u\n",
           (unsigned int)RingBufferAvailable(&rb));

    printf("Buffer Full     : %s\n",
           IsRingBufferFull(&rb) ? "YES" : "NO");

    /* Test buffer overflow */
    if (RingBufferWrite(&rb, 0xFFU) == 0U)
    {
        printf("\nWrite FF : FAILED (Buffer Full)\n");
    }

    /* Read two bytes */
    printf("\n");

    for (uint8_t i = 0U; i < 2U; i++)
    {
        if (RingBufferRead(&rb, &received_byte))
        {
            printf("Read Byte : %02X\n",
                   (unsigned int)received_byte);
        }
    }

    /* Write additional bytes to demonstrate wraparound */
    printf("\nWrite 50 : %s\n",
           RingBufferWrite(&rb, 0x50U)
           ? "SUCCESS" : "FAILED");

    printf("Write 60 : %s\n",
           RingBufferWrite(&rb, 0x60U)
           ? "SUCCESS" : "FAILED");

    printf("\nFinal Ring Buffer:\n");
    DisplayRingBuffer(&rb);

    printf("\nHead Index      : %u\n",
           (unsigned int)rb.head);

    printf("Tail Index      : %u\n",
           (unsigned int)rb.tail);

    printf("Available Bytes : %u\n",
           (unsigned int)RingBufferAvailable(&rb));

    printf("Buffer Empty    : %s\n",
           IsRingBufferEmpty(&rb) ? "YES" : "NO");

    printf("Buffer Full     : %s\n",
           IsRingBufferFull(&rb) ? "YES" : "NO");

    return 0;
}

