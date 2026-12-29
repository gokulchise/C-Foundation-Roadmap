#ifndef START_H
#define START_H
#include <stdbool.h>
typedef enum { RESET, CONFIGURE, ENABLE } Step;
typedef bool (*Execute)(void *,Step);
bool Start_Device(Execute execute, void *ctx);
#endif
