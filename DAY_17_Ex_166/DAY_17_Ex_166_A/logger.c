#include "logger.h"
#if FEATURE_LOGGING
#include <stdio.h>
#include <stdarg.h>
void Logger_Print(const char *func, const char *fmt, ...)
{
    va_list args;
    printf("[LOG:%s] ", func);
    va_start(args, fmt); vprintf(fmt, args); va_end(args);
    putchar('\n');
}
#else
_Static_assert(!FEATURE_LOGGING, "Logging disabled");
#endif
