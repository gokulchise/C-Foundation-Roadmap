#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>
#include <assert.h>

/* Global variables */
int32_t global_initialized = 100;
int32_t global_uninitialized;

/* Static global variables */
static int32_t static_initialized = 200;
static int32_t static_uninitialized;

/* Read-only global constant */
const int32_t global_constant = 300;

/* Display an int32_t object's memory information */
void Memory_PrintInfo(const char *name,
                      const void *address,
                      size_t size,
                      const char *region)
{
    printf("%-24s %6" PRId32 " %4zu B  %-8s %p\n",
           name,
           *(const int32_t *)address,
           size,
           region,
           (void *)address);
}

/* Demonstrate different memory regions */
void Memory_Demonstrate(void)
{
    /* Automatic local variable */
    int32_t local_variable = 400;

    /* Static local variable */
    static int32_t local_static = 500;

    /* Dynamically allocated memory */
    int32_t *heap_variable = malloc(sizeof(*heap_variable));

    /* Validate memory allocation */
    if (heap_variable == NULL)
    {
        fputs("Memory allocation failed\n", stderr);

        exit(EXIT_FAILURE);
    }

    *heap_variable = 600;

    puts("--- C Program Memory Layout ---\n");

    printf("%-24s %6s %6s  %-8s %s\n",
           "Variable", "Value", "Size",
           "Region", "Address");

    /* Initialized global variable */
    Memory_PrintInfo("Global Initialized",
                     &global_initialized,
                     sizeof(global_initialized),
                     ".data");

    /* Uninitialized global variable */
    Memory_PrintInfo("Global Uninitialized",
                     &global_uninitialized,
                     sizeof(global_uninitialized),
                     ".bss");

    /* Initialized static variable */
    Memory_PrintInfo("Static Initialized",
                     &static_initialized,
                     sizeof(static_initialized),
                     ".data");

    /* Uninitialized static variable */
    Memory_PrintInfo("Static Uninitialized",
                     &static_uninitialized,
                     sizeof(static_uninitialized),
                     ".bss");

    /* Global constant */
    Memory_PrintInfo("Global Constant",
                     &global_constant,
                     sizeof(global_constant),
                     ".rodata");

    /* Automatic local variable */
    Memory_PrintInfo("Local Variable",
                     &local_variable,
                     sizeof(local_variable),
                     "Stack");

    /* Static local variable */
    Memory_PrintInfo("Local Static",
                     &local_static,
                     sizeof(local_static),
                     ".data");

    /* Dynamically allocated integer */
    Memory_PrintInfo("Heap Variable",
                     heap_variable,
                     sizeof(*heap_variable),
                     "Heap");

    /* Verification */
    puts("\n--- Verification ---\n");

    assert(global_uninitialized == 0 &&
           static_uninitialized == 0);

    puts("Zero Initialization Test : PASSED");

    assert(*heap_variable == 600);

    puts("Memory Allocation Test   : PASSED");

    /* Release dynamically allocated memory */
    free(heap_variable);

    heap_variable = NULL;

    puts("Memory Release           : COMPLETED");

    puts("\nMemory Layout Status: COMPLETED");
}

/* Main function */
int main(void)
{
    Memory_Demonstrate();

    return EXIT_SUCCESS;
}