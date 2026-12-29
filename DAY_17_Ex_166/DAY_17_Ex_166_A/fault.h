#ifndef FAULT_H
#define FAULT_H
#include "config.h"
#define ENUM(n,s) n,
typedef enum { FAULT_LIST(ENUM) FAULT_COUNT } Fault_t;
#undef ENUM
const char *Fault_Name(Fault_t fault);
#endif
