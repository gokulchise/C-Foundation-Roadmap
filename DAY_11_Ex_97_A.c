
#include <stdio.h>
#include <stdint.h>
#include <limits.h>
#include <inttypes.h>

/* Display signed integer information */
static void PrintSigned(const char *name,
                        size_t bytes,
                        intmax_t min,
                        intmax_t max)
{
    printf("%-20s %5zu %5zu %21" PRIdMAX
           " %20" PRIdMAX "\n",
           name, bytes, bytes * CHAR_BIT, min, max);
}

/* Display unsigned integer information */
static void PrintUnsigned(const char *name,
                          size_t bytes,
                          uintmax_t max)
{
    printf("%-20s %5zu %5zu %21u %20" PRIuMAX "\n",
           name, bytes, bytes * CHAR_BIT, 0U, max);
}

/* Display table header */
static void PrintHeader(void)
{
    printf("%-20s %5s %5s %21s %20s\n",
           "Type", "Bytes", "Bits", "Minimum", "Maximum");
}

/* Display standard integer types */
void PrintStandardIntegerTypes(void)
{
    printf("Standard Integer Types:\n\n");

    PrintHeader();

    PrintSigned("char", sizeof(char),
                CHAR_MIN, CHAR_MAX);

    PrintSigned("short", sizeof(short),
                SHRT_MIN, SHRT_MAX);

    PrintSigned("int", sizeof(int),
                INT_MIN, INT_MAX);

    PrintSigned("long", sizeof(long),
                LONG_MIN, LONG_MAX);

    PrintSigned("long long", sizeof(long long),
                LLONG_MIN, LLONG_MAX);

    PrintUnsigned("unsigned int",
                  sizeof(unsigned int), UINT_MAX);

    PrintUnsigned("unsigned long",
                  sizeof(unsigned long), ULONG_MAX);

    PrintUnsigned("unsigned long long",
                  sizeof(unsigned long long), ULLONG_MAX);
}

/* Display fixed-width integer types */
void PrintFixedWidthIntegerTypes(void)
{
    printf("\nFixed-Width Integer Types:\n\n");

    PrintHeader();

    PrintSigned("int8_t", sizeof(int8_t),
                INT8_MIN, INT8_MAX);

    PrintUnsigned("uint8_t", sizeof(uint8_t),
                  UINT8_MAX);

    PrintSigned("int16_t", sizeof(int16_t),
                INT16_MIN, INT16_MAX);

    PrintUnsigned("uint16_t", sizeof(uint16_t),
                  UINT16_MAX);

    PrintSigned("int32_t", sizeof(int32_t),
                INT32_MIN, INT32_MAX);

    PrintUnsigned("uint32_t", sizeof(uint32_t),
                  UINT32_MAX);

    PrintSigned("int64_t", sizeof(int64_t),
                INT64_MIN, INT64_MAX);

    PrintUnsigned("uint64_t", sizeof(uint64_t),
                  UINT64_MAX);
}

/* Compile-time integer width verification */
void VerifyIntegerWidths(void)
{
    _Static_assert(sizeof(int8_t) * CHAR_BIT == 8,
                   "int8_t width");

    _Static_assert(sizeof(uint8_t) * CHAR_BIT == 8,
                   "uint8_t width");

    _Static_assert(sizeof(int16_t) * CHAR_BIT == 16,
                   "int16_t width");

    _Static_assert(sizeof(uint16_t) * CHAR_BIT == 16,
                   "uint16_t width");

    _Static_assert(sizeof(int32_t) * CHAR_BIT == 32,
                   "int32_t width");

    _Static_assert(sizeof(uint32_t) * CHAR_BIT == 32,
                   "uint32_t width");

    _Static_assert(sizeof(int64_t) * CHAR_BIT == 64,
                   "int64_t width");

    _Static_assert(sizeof(uint64_t) * CHAR_BIT == 64,
                   "uint64_t width");

    printf("\nInteger Width Verification: PASSED\n");
}

/* Main function */
int main(void)
{
    PrintStandardIntegerTypes();

    PrintFixedWidthIntegerTypes();

    VerifyIntegerWidths();

    return 0;
}

