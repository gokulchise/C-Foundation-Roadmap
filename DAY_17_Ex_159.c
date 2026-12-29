/*

Exercise 159: 
	X-Macros — Enumeration and String Generation
Difficulty: 
	Advanced
Concepts: 
	X-macros, enumeration generation, stringification, lookup tables and single source of truth.

1. Objective
	Develop an industrial error-code management system using X-macros to automatically generate enumerations and their corresponding error-name and description strings from a single definition list.

*/

#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <stdlib.h>

/* Single source of truth */
#define ERROR_LIST(X)                              \
    X(ERR_NONE,         "No error")                \
    X(ERR_TIMEOUT,      "Communication timeout")   \
    X(ERR_OVERVOLTAGE,  "Overvoltage detected")     \
    X(ERR_UNDERVOLTAGE, "Undervoltage detected")    \
    X(ERR_OVERCURRENT,  "Overcurrent detected")     \
    X(ERR_OVERTEMP,     "Overtemperature detected") \
    X(ERR_SENSOR,       "Sensor failure")          \
    X(ERR_MEMORY,       "Memory failure")

/* Generate enumeration */
#define GENERATE_ENUM(name, description) name,
typedef enum
{
    ERROR_LIST(GENERATE_ENUM)
    ERR_COUNT
} ErrorCode_t;
#undef GENERATE_ENUM

/* Generate error names */
#define GENERATE_NAME(name, description) #name,
static const char *const error_names[] = {
    ERROR_LIST(GENERATE_NAME)
};
#undef GENERATE_NAME

/* Generate error descriptions */
#define GENERATE_DESCRIPTION(name, description) description,
static const char *const error_descriptions[] = {
    ERROR_LIST(GENERATE_DESCRIPTION)
};
#undef GENERATE_DESCRIPTION

#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
_Static_assert(ARRAY_SIZE(error_names) == ERR_COUNT,
               "Error name table size mismatch");
_Static_assert(ARRAY_SIZE(error_descriptions) == ERR_COUNT,
               "Error description table size mismatch");

bool Error_IsValid(ErrorCode_t code)
{
    return (uintmax_t)code < (uintmax_t)ERR_COUNT;
}

const char *Error_GetName(ErrorCode_t code)
{
    if (!Error_IsValid(code))
        return "UNKNOWN_ERROR";
    return error_names[(size_t)code];
}

const char *Error_GetDescription(ErrorCode_t code)
{
    if (!Error_IsValid(code))
        return "Invalid error code";
    return error_descriptions[(size_t)code];
}

void Error_Print(ErrorCode_t code)
{
    printf("Error Code  : %" PRIuMAX "\n", (uintmax_t)code);
    printf("Error Name  : %s\n", Error_GetName(code));
    printf("Description : %s\n", Error_GetDescription(code));
}

void Error_PrintAll(void)
{
    puts("Code  Name               Description");
    for (size_t i = 0U; i < ARRAY_SIZE(error_names); ++i)
    {
        ErrorCode_t code = (ErrorCode_t)i;
        printf("%-6zu%-19s%s\n", i, Error_GetName(code),
               Error_GetDescription(code));
    }
    printf("\nTotal Error Codes: %zu\n", ARRAY_SIZE(error_names));
}

#define CHECK(c) do { \
    if (!(c)) { \
        fprintf(stderr, "Test failed at line %d: %s\n", __LINE__, #c); \
        exit(EXIT_FAILURE); \
    } \
} while (0)

static void Test(void)
{
    /* Check every generated entry against the master list */
#define CHECK_ENTRY(name, description) \
    CHECK(Error_IsValid(name)); \
    CHECK(strcmp(Error_GetName(name), #name) == 0); \
    CHECK(strcmp(Error_GetDescription(name), description) == 0);
    ERROR_LIST(CHECK_ENTRY)
#undef CHECK_ENTRY

    /* Check invalid codes, including the sentinel */
    const ErrorCode_t invalid[] = {
        ERR_COUNT, (ErrorCode_t)-1, (ErrorCode_t)99
    };
    for (size_t i = 0U; i < ARRAY_SIZE(invalid); ++i)
    {
        CHECK(!Error_IsValid(invalid[i]));
        CHECK(strcmp(Error_GetName(invalid[i]), "UNKNOWN_ERROR") == 0);
        CHECK(strcmp(Error_GetDescription(invalid[i]),
                     "Invalid error code") == 0);
    }
    puts("All included checks: PASSED");
}

int main(void)
{
    puts("--- X-Macros: Enumeration and String Generation ---");
    puts("\n--- Generated Error Database ---\n");
    Error_PrintAll();
    puts("\n--- Individual Error Lookup ---\n");
    Error_Print(ERR_OVERCURRENT);
    puts("\n--- Invalid Error Lookup ---\n");
    Error_Print((ErrorCode_t)99);
    puts("\n--- Verification ---");
    Test();
    puts("\nX-Macro Management Status: COMPLETED");
    return EXIT_SUCCESS;
}
