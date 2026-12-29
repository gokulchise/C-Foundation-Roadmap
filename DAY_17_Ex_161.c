/*

Exercise 161: 
	Generic Programming Using _Generic and Macros
Difficulty: 
	Advanced
Concepts: 
	C11 generic selection, compile-time type detection, type-specific functions, generic interfaces and macro-based function dispatch.

1. Objective
	Develop a generic sensor data processing system using _Generic to automatically select the appropriate function based on the input data type, without runtime type checking.


*/

#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

/* Type-specific functions */
void Print_U8(uint8_t v)   { printf("[uint8_t]  : %" PRIu8 "\n", v); }
void Print_U16(uint16_t v) { printf("[uint16_t] : %" PRIu16 "\n", v); }
void Print_U32(uint32_t v) { printf("[uint32_t] : %" PRIu32 "\n", v); }
void Print_I16(int16_t v)  { printf("[int16_t]  : %" PRId16 "\n", v); }
void Print_I32(int32_t v)  { printf("[int32_t]  : %" PRId32 "\n", v); }
void Print_Float(float v)  { printf("[float]    : %.2f\n", (double)v); }
void Print_Double(double v){ printf("[double]   : %.2f\n", v); }

/* Generic interfaces */
#define TYPE_NAME(x) _Generic((x), \
    uint8_t: "uint8_t", uint16_t: "uint16_t", \
    uint32_t: "uint32_t", int16_t: "int16_t", \
    int32_t: "int32_t", float: "float", double: "double", \
    default: "UNKNOWN")

#define TYPE_SIZE(x) (sizeof(x))

#define PRINT_VALUE(x) _Generic((x), \
    uint8_t: Print_U8, uint16_t: Print_U16, \
    uint32_t: Print_U32, int16_t: Print_I16, \
    int32_t: Print_I32, float: Print_Float, double: Print_Double \
)((x))

#define IS_SUPPORTED(x) _Generic((x), \
    uint8_t: true, uint16_t: true, uint32_t: true, \
    int16_t: true, int32_t: true, float: true, double: true, \
    default: false)

#define SHOW_TYPE(x) printf("%-12s: %s\n", #x, TYPE_NAME(x))
#define SHOW_SIZE(x) printf("%-9s: %zu bytes\n", TYPE_NAME(x), TYPE_SIZE(x))

#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Check failed at line %d: %s\n", __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static void Test(void)
{
    CHECK(strcmp(TYPE_NAME((uint8_t)0), "uint8_t") == 0);
    CHECK(strcmp(TYPE_NAME((uint16_t)0), "uint16_t") == 0);
    CHECK(strcmp(TYPE_NAME((uint32_t)0), "uint32_t") == 0);
    CHECK(strcmp(TYPE_NAME((int16_t)0), "int16_t") == 0);
    CHECK(strcmp(TYPE_NAME((int32_t)0), "int32_t") == 0);
    CHECK(strcmp(TYPE_NAME(3.3f), "float") == 0);
    CHECK(strcmp(TYPE_NAME(3.3), "double") == 0);
    CHECK(IS_SUPPORTED((uint8_t)0) && IS_SUPPORTED((uint16_t)0));
    CHECK(IS_SUPPORTED((uint32_t)0) && IS_SUPPORTED((int16_t)0));
    CHECK(IS_SUPPORTED((int32_t)0) && IS_SUPPORTED(0.0f) && IS_SUPPORTED(0.0));
    CHECK(!IS_SUPPORTED((void *)0));
    CHECK(strcmp(TYPE_NAME((void *)0), "UNKNOWN") == 0);
    CHECK(TYPE_SIZE((uint32_t)0) == sizeof(uint32_t));

    uint8_t counter = 10U;
    CHECK(strcmp(TYPE_NAME(counter++), "uint8_t") == 0);
    CHECK(IS_SUPPORTED(counter++));
    CHECK(TYPE_SIZE(counter++) == sizeof(uint8_t));
    CHECK(counter == 10U);
}

int main(void)
{
    uint8_t status = 1U;
    uint16_t adc_value = 2500U;
    uint32_t timestamp = 100000U;
    int16_t temperature = -365;
    int32_t current = -1500;
    float voltage = 3.3f;
    double pressure = 101325.75;

    puts("--- Generic Programming Using _Generic ---");
    puts("\n--- Data Type Identification ---");
    SHOW_TYPE(status);
    SHOW_TYPE(adc_value);
    SHOW_TYPE(timestamp);
    SHOW_TYPE(temperature);
    SHOW_TYPE(current);
    SHOW_TYPE(voltage);
    SHOW_TYPE(pressure);

    puts("\n--- Data Type Size ---");
    SHOW_SIZE(status);
    SHOW_SIZE(adc_value);
    SHOW_SIZE(timestamp);
    SHOW_SIZE(temperature);
    SHOW_SIZE(current);
    SHOW_SIZE(voltage);
    SHOW_SIZE(pressure);

    puts("\n--- Generic Value Printing ---");
    PRINT_VALUE(status);
    PRINT_VALUE(adc_value);
    PRINT_VALUE(timestamp);
    PRINT_VALUE(temperature);
    PRINT_VALUE(current);
    PRINT_VALUE(voltage);
    PRINT_VALUE(pressure);

    puts("\n--- Unsupported Type Detection ---");
    printf("Pointer Type : %s\n", TYPE_NAME((void *)0));
    printf("Supported    : %s\n", IS_SUPPORTED((void *)0) ? "YES" : "NO");

    puts("\n--- Single Evaluation Test ---");
    uint8_t counter = 10U;
    printf("Original Value : %" PRIu8 "\n", counter);
    PRINT_VALUE(counter++);
    printf("Updated Value  : %" PRIu8 "\n", counter);
    CHECK(counter == 11U);

#ifdef TEST_UNSUPPORTED_TYPE
    PRINT_VALUE((void *)0); /* Intentionally fails to compile */
#endif

    Test();
    puts("\nAll included checks: PASSED");
    puts("Generic Programming Status: COMPLETED");
    return EXIT_SUCCESS;
}

