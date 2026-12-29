#ifndef LOGGER_H
#define LOGGER_H
#include "config.h"
#if FEATURE_LOGGING
void Logger_Print(const char *func, const char *fmt, ...);
#define LOG(...) do { Logger_Print(__func__, __VA_ARGS__); } while (0)
#else
#define LOG(...) do { } while (0)
#endif
#endif
