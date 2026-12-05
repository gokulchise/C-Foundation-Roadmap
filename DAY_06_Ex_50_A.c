
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

/* Display array elements */
void PrintArray(const uint16_t *ptr, uint16_t size)
{
    if ((ptr == NULL) || (size == 0U))
    {
        return;
    }

    for (uint16_t i = 0U; i < size; i++)
    {
        printf("%u ", (unsigned int)*ptr);
        ptr++;
    }

    printf("\n");
}

/* Calculate sum */
uint32_t CalculateSum(const uint16_t *ptr, uint16_t size)
{
    uint32_t sum = 0U;

    if ((ptr == NULL) || (size == 0U))
    {
        return 0U;
    }

    for (uint16_t i = 0U; i < size; i++)
    {
        sum += *ptr;
        ptr++;
    }

    return sum;
}

/* Calculate integer average */
uint16_t CalculateAverage(const uint16_t *ptr, uint16_t size)
{
    if ((ptr == NULL) || (size == 0U))
    {
        return 0U;
    }

    return (uint16_t)(CalculateSum(ptr, size) / size);
}

/* Count even elements */
uint16_t CountEven(const uint16_t *ptr, uint16_t size)
{
    uint16_t count = 0U;

    if ((ptr == NULL) || (size == 0U))
    {
        return 0U;
    }

    for (uint16_t i = 0U; i < size; i++)
    {
        if ((*ptr & 0x01U) == 0U)
        {
            count++;
        }

        ptr++;
    }

    return count;
}

/* Count odd elements */
uint16_t CountOdd(const uint16_t *ptr, uint16_t size)
{
    uint16_t count = 0U;

    if ((ptr == NULL) || (size == 0U))
    {
        return 0U;
    }

    for (uint16_t i = 0U; i < size; i++)
    {
        if ((*ptr & 0x01U) != 0U)
        {
            count++;
        }

        ptr++;
    }

    return count;
}

/* Main function */
int main(void)
{
    uint16_t data[] = {10, 25, 30, 45, 50, 65};

    uint16_t size = (uint16_t)(sizeof(data) /
                               sizeof(data[0]));

    uint32_t sum = CalculateSum(data, size);
    uint16_t average = CalculateAverage(data, size);
    uint16_t even_count = CountEven(data, size);
    uint16_t odd_count = CountOdd(data, size);

    printf("Array Elements:\n");
    PrintArray(data, size);

    printf("\nTotal Elements : %u\n", (unsigned int)size);
    printf("Sum            : %" PRIu32 "\n", sum);
    printf("Average        : %u\n", (unsigned int)average);
    printf("Even Count     : %u\n", (unsigned int)even_count);
    printf("Odd Count      : %u\n", (unsigned int)odd_count);

    return 0;
}

