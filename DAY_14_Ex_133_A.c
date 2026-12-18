#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <assert.h>

/* Configuration macros */
#define FIRMWARE_VERSION 105
#define CHANNEL_ID       2
#define ADC_RESOLUTION   12

/* Stringification macros */
#define STRINGIFY_RAW(x) #x
#define STRINGIFY(x) STRINGIFY_RAW(x)

/* Token-pasting macros */
#define CONCAT_RAW(a, b) a##b
#define CONCAT(a, b) CONCAT_RAW(a, b)

/* Generate sensor variable identifier */
#define SENSOR_VALUE(id) CONCAT(sensor_, id)

/* Generate sensor variable declaration */
#define DECLARE_SENSOR(id, value) \
    static uint32_t SENSOR_VALUE(id) = (value)

/* Display variable name and value */
#define PRINT_VARIABLE(var) \
    printf("%s = %" PRIu32 "\n", STRINGIFY(var), (var))

/* Generate sensor reader function */
#define DEFINE_SENSOR_READER(id) \
    static uint32_t CONCAT(Sensor_Read_, id)(void) \
    { \
        return SENSOR_VALUE(id); \
    }

/* Sensor variables */
static uint32_t sensor_1 = 250U;
static uint32_t sensor_2 = 350U;
static uint32_t sensor_3 = 450U;

/* Generate sensor_4 */
DECLARE_SENSOR(4, 550U);

/* Generate sensor reader functions */
DEFINE_SENSOR_READER(1)
DEFINE_SENSOR_READER(2)
DEFINE_SENSOR_READER(3)

/* Test stringification */
void Macro_TestStringification(void)
{
    puts("--- Stringification ---\n");

    printf("Raw Firmware Macro : %s\n",
           STRINGIFY_RAW(FIRMWARE_VERSION));

    printf("Expanded Firmware  : %s\n",
           STRINGIFY(FIRMWARE_VERSION));

    printf("ADC Resolution     : %s\n",
           STRINGIFY(ADC_RESOLUTION));

    printf("Variable Name      : %s\n",
           STRINGIFY_RAW(sensor_1));

    /* Verification */
    assert(strcmp(STRINGIFY_RAW(sensor_1),
                  "sensor_1") == 0);

    assert(strcmp(STRINGIFY_RAW(FIRMWARE_VERSION),
                  "FIRMWARE_VERSION") == 0);

    assert(strcmp(STRINGIFY(FIRMWARE_VERSION),
                  "105") == 0);

    assert(strcmp(STRINGIFY(ADC_RESOLUTION),
                  "12") == 0);
}

/* Test token pasting */
void Macro_TestTokenPasting(void)
{
    puts("\n--- Token Pasting ---\n");

    PRINT_VARIABLE(sensor_1);
    PRINT_VARIABLE(sensor_2);
    PRINT_VARIABLE(sensor_3);
    PRINT_VARIABLE(SENSOR_VALUE(4));

    printf("\nSelected Channel   : %" PRIu32 "\n",
           SENSOR_VALUE(CHANNEL_ID));

    /* Verification */
    assert(CONCAT(sensor_, 2) == 350U);

    assert(CONCAT(sensor_, CHANNEL_ID) == 350U);

    assert(SENSOR_VALUE(3) == 450U);

    assert(SENSOR_VALUE(CHANNEL_ID) == 350U);

    assert(SENSOR_VALUE(4) == 550U);

    assert(strcmp(
        STRINGIFY(CONCAT(sensor_, CHANNEL_ID)),
        "sensor_2") == 0);
}

/* Test generated functions */
void Macro_TestGeneratedFunctions(void)
{
    puts("\n--- Generated Functions ---\n");

    printf("Sensor_Read_1() : %" PRIu32 "\n",
           Sensor_Read_1());

    printf("Sensor_Read_2() : %" PRIu32 "\n",
           Sensor_Read_2());

    printf("Sensor_Read_3() : %" PRIu32 "\n",
           Sensor_Read_3());

    /* Verification */
    assert(Sensor_Read_1() == 250U);

    assert(Sensor_Read_2() == 350U);

    assert(Sensor_Read_3() == 450U);

    assert(CONCAT(Sensor_Read_, CHANNEL_ID)() == 350U);
}

/* Main function */
int main(void)
{
    puts("--- Stringification and Token Pasting ---\n");

    Macro_TestStringification();

    Macro_TestTokenPasting();

    Macro_TestGeneratedFunctions();

    puts("\n--- Verification ---\n");

    puts("Stringification Test      : PASSED");
    puts("Macro Expansion Test      : PASSED");
    puts("Token Pasting Test        : PASSED");
    puts("Variable Generation Test  : PASSED");
    puts("Function Generation Test  : PASSED");
    puts("Channel Selection Test    : PASSED");

    puts("\nMacro Generation Status: COMPLETED");

    return 0;
}