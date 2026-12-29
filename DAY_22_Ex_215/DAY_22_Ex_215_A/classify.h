#ifndef CLASSIFY_H
#define CLASSIFY_H
#include <stdint.h>
typedef enum { LOW,NORMAL,HIGH } Class;
Class Classify(int32_t v);
#endif
