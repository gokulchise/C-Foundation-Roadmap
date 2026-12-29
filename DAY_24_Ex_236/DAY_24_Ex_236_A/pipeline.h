#ifndef PIPELINE_H
#define PIPELINE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct{bool valid;int64_t q16;} Pipeline;
typedef struct{int32_t mv,calibrated,filtered;bool alarm;} Reading;
bool Pipeline_Update(Pipeline *p,uint16_t raw,Reading *out);
#endif
