#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>
#include <assert.h>

/* Global variable - file scope */
int32_t global_value = 100;

/* Access global variable */
void Global_Display(void)
{
    printf("Global Value         : %" PRId32 "\n",
           global_value);
}

/* Modify global variable */
void Global_Update(int32_t value)
{
    global_value = value;
}

/* Demonstrate independent local variable */
void Local_Demonstrate(void)
{
    int32_t local_value = 250;

    printf("Function Local Value : %" PRId32 "\n",
           local_value);
}

/* Demonstrate nested block scope */
void Block_Demonstrate(void)
{
    int32_t local_value = 200;

    printf("Before Block         : %" PRId32 "\n",
           local_value);

    {
        int32_t local_value = 300;

        printf("Inside Block         : %" PRId32 "\n",
               local_value);

        assert(local_value == 300);
    }

    printf("After Block          : %" PRId32 "\n",
           local_value);

    assert(local_value == 200);
}

/* Demonstrate global variable shadowing */
void Shadow_Demonstrate(void)
{
    int32_t global_value = 999;

    printf("Local Shadow Value   : %" PRId32 "\n",
           global_value);

    assert(global_value == 999);
}

/* Demonstrate pass-by-value */
void Parameter_Demonstrate(int32_t value)
{
    printf("Parameter Before     : %" PRId32 "\n",
           value);

    value = 100;

    printf("Parameter After      : %" PRId32 "\n",
           value);
}

/* Main function */
int main(void)
{
    int32_t local_value = 200;
    int32_t caller_value = 50;

    puts("--- Local and Global Variable Scope ---\n");

    /* 1. Global variable demonstration */
    puts("Global Variable:");

    Global_Display();

    assert(global_value == 100);

    Global_Update(500);

    Global_Display();

    assert(global_value == 500);

    /* 2. Local variable demonstration */
    puts("\nLocal Variables:");

    printf("main() Local Value   : %" PRId32 "\n",
           local_value);

    Local_Demonstrate();

    printf("main() Local Value   : %" PRId32 "\n",
           local_value);

    assert(local_value == 200);

    /* 3. Nested block demonstration */
    puts("\nNested Block Scope:");

    Block_Demonstrate();

    /* 4. Variable shadowing */
    puts("\nVariable Shadowing:");

    Shadow_Demonstrate();

    printf("Actual Global Value  : %" PRId32 "\n",
           global_value);

    assert(global_value == 500);

    /* 5. Function parameter demonstration */
    puts("\nFunction Parameter:");

    printf("Caller Value Before  : %" PRId32 "\n",
           caller_value);

    Parameter_Demonstrate(caller_value);

    printf("Caller Value After   : %" PRId32 "\n",
           caller_value);

    assert(caller_value == 50);

    /* 6. Verification */
    puts("\n--- Verification ---\n");

    puts("Global Access Test       : PASSED");
    puts("Local Independence Test  : PASSED");
    puts("Block Scope Test         : PASSED");
    puts("Shadowing Test           : PASSED");
    puts("Pass-by-Value Test       : PASSED");

    puts("\nVariable Scope Status: COMPLETED");

    return 0;
}
