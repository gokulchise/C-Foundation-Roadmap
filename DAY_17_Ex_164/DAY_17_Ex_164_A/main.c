#include "config.h"
#include "system.h"
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    puts("--- Compile-Time Feature Configuration ---\n");
    System_PrintConfig();
    System_Init();
    System_Run();
    puts("\nFeature Configuration Status: COMPLETED");
    return EXIT_SUCCESS;
}
