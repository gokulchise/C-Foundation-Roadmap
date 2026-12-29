#ifndef LIFECYCLE_H
#define LIFECYCLE_H
#include <stdbool.h>
typedef struct { bool (*acquire)(void *,unsigned); void (*release)(void *,unsigned); void *ctx; unsigned count; } Lifecycle;
bool Lifecycle_Start(Lifecycle *l);
void Lifecycle_Stop(Lifecycle *l);
#endif
