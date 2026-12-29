#include "counter.h"
#include <stddef.h>
struct Counter { bool used; uint32_t count; };
static Counter pool[2];
static bool valid(const Counter *c)
{
    for (size_t i=0; i<2; ++i)
        if (c == &pool[i]) return pool[i].used;
    return false;
}
Counter *Counter_Open(void)
{
    for (size_t i=0; i<2; ++i) if (!pool[i].used) {
        pool[i] = (Counter){true, 0U}; return &pool[i];
    }
    return NULL;
}
bool Counter_Add(Counter *c, uint32_t delta)
{
    if (!valid(c) || delta > UINT32_MAX-c->count) return false;
    c->count += delta; return true;
}
bool Counter_Read(const Counter *c, uint32_t *out)
{
    if (!out || !valid(c)) return false;
    *out = c->count; return true;
}
bool Counter_Close(Counter *c)
{
    if (!valid(c)) return false;
    c->used = false; return true;
}
