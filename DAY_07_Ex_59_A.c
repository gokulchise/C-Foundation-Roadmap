
#include <stdio.h>
#include <stdint.h>

#define STACK_SIZE    (5U)

/* Stack structure */
typedef struct
{
    uint16_t data[STACK_SIZE];
    uint16_t count;
} Stack_t;

/* Initialize stack */
void StackInit(Stack_t *stack)
{
    if (stack != NULL)
    {
        stack->count = 0U;
    }
}

/* Check whether stack is empty */
uint8_t IsStackEmpty(const Stack_t *stack)
{
    if (stack == NULL)
    {
        return 0U;
    }

    return (stack->count == 0U) ? 1U : 0U;
}

/* Check whether stack is full */
uint8_t IsStackFull(const Stack_t *stack)
{
    if (stack == NULL)
    {
        return 0U;
    }

    return (stack->count >= STACK_SIZE) ? 1U : 0U;
}

/* Insert an element into the stack */
uint8_t Push(Stack_t *stack, uint16_t value)
{
    if ((stack == NULL) || IsStackFull(stack))
    {
        return 0U;
    }

    stack->data[stack->count] = value;
    stack->count++;

    return 1U;
}

/* Remove the top element */
uint8_t Pop(Stack_t *stack, uint16_t *value)
{
    if ((stack == NULL) ||
        (value == NULL) ||
        IsStackEmpty(stack) ||
        (stack->count > STACK_SIZE))
    {
        return 0U;
    }

    stack->count--;
    *value = stack->data[stack->count];

    return 1U;
}

/* Read the top element without removing it */
uint8_t Peek(const Stack_t *stack, uint16_t *value)
{
    if ((stack == NULL) ||
        (value == NULL) ||
        IsStackEmpty(stack) ||
        (stack->count > STACK_SIZE))
    {
        return 0U;
    }

    *value = stack->data[stack->count - 1U];

    return 1U;
}

/* Display stack elements from top to bottom */
void DisplayStack(const Stack_t *stack)
{
    if ((stack == NULL) ||
        (stack->count > STACK_SIZE))
    {
        return;
    }

    if (IsStackEmpty(stack))
    {
        printf("Stack is Empty\n");
        return;
    }

    for (uint16_t i = stack->count; i > 0U; i--)
    {
        printf("%u ", (unsigned int)stack->data[i - 1U]);
    }

    printf("\n");
}

/* Main function */
int main(void)
{
    Stack_t stack;
    uint16_t value = 0U;

    StackInit(&stack);

    /* Push five elements */
    for (uint16_t i = 10U; i <= 50U; i += 10U)
    {
        printf("Push %u : %s\n",
               (unsigned int)i,
               Push(&stack, i) ? "SUCCESS" : "FAILED");
    }

    printf("\nStack (Top to Bottom):\n");
    DisplayStack(&stack);

    /* Test stack overflow */
    if (Push(&stack, 60U) == 0U)
    {
        printf("\nPush 60 : FAILED (Stack Overflow)\n");
    }

    /* Read top element */
    if (Peek(&stack, &value))
    {
        printf("\nPeek Value : %u\n", (unsigned int)value);
    }

    /* Remove two elements */
    if (Pop(&stack, &value))
    {
        printf("Pop Value  : %u\n", (unsigned int)value);
    }

    if (Pop(&stack, &value))
    {
        printf("Pop Value  : %u\n", (unsigned int)value);
    }

    printf("\nRemaining Stack:\n");
    DisplayStack(&stack);

    printf("\nStack Count : %u\n",
           (unsigned int)stack.count);

    printf("Stack Empty : %s\n",
           IsStackEmpty(&stack) ? "YES" : "NO");

    printf("Stack Full  : %s\n",
           IsStackFull(&stack) ? "YES" : "NO");

    return 0;
}


