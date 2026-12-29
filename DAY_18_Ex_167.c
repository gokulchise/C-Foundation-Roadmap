/*

Exercise 167 — Callback Registration with User Context
Objective: 
	Register a common sensor callback with separate context objects for independent sensor instances.

Required APIs: 
	Sensor_Register(), Sensor_Unregister(), Sensor_Publish().

typedef void (*SampleCallback)(int32_t value,
                               void *context);
							   
Explanation: 
	- The callback receives both the measured value and a pointer to its instance-specific data. 
	- Multiple sensors can reuse the same callback without sharing their accumulated statistics.
	
*/

#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <assert.h>
typedef void (*SampleCallback)(int32_t value, void *context);
typedef struct { SampleCallback callback; void *context; } Sensor_t;
typedef struct { uint32_t count; int64_t total; } Stats_t;
static bool Sensor_Register(Sensor_t *s, SampleCallback cb, void *ctx)
{
    if (!s || !cb) return false;
    s->callback = cb; s->context = ctx; return true;
}
static void Sensor_Unregister(Sensor_t *s) { if (s) *s=(Sensor_t){0}; }
static bool Sensor_Publish(Sensor_t *s, int32_t value)
{
    if (!s || !s->callback) return false;
    s->callback(value,s->context); return true;
}
static void Collect(int32_t value, void *ctx)
{
    Stats_t *s=ctx; ++s->count; s->total+=value;
}
int main(void)
{
    Sensor_t a={0}, b={0}; Stats_t x={0}, y={0};
    assert(!Sensor_Publish(&a,100));
    assert(!Sensor_Register(NULL,Collect,&x));
    assert(!Sensor_Register(&a,NULL,&x));
    assert(Sensor_Register(&a,Collect,&x)); assert(Sensor_Register(&b,Collect,&y));
    assert(Sensor_Publish(&a,100)); assert(Sensor_Publish(&a,300)); assert(Sensor_Publish(&b,900));
    assert(x.count==2 && x.total==400 && y.count==1 && y.total==900);
    printf("Sensor A: count=%" PRIu32 ", average=%" PRId64 "\n",x.count,x.total/x.count);
    printf("Sensor B: count=%" PRIu32 ", average=%" PRId64 "\n",y.count,y.total/y.count);
    Sensor_Unregister(&a); assert(!Sensor_Publish(&a,500));
    puts("Callback unregister: PASSED\nAll checks: PASSED");
}
