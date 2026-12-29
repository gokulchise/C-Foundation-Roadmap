/* 

Exercise 169 — Generic Driver Interface Using Function Pointers

Objective: 
	Develop a common voltage measurement interface for simulated ADC and I2C devices.



typedef struct
{
    bool (*init)(void *context);
    bool (*read)(void *context, int32_t *value);

} DriverOps_t;

Explanation: 
	- Each driver provides its own operations table and context. 
	- Application code calls the same interface regardless of the underlying peripheral.

*/


#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
#include <assert.h>
typedef struct { bool (*init)(void *); bool (*read)(void *,int32_t *); } DriverOps_t;
typedef struct { const DriverOps_t *ops; void *context; } Driver_t;
typedef struct { bool ready; int32_t raw; } Adc_t;
typedef struct { bool ready; int32_t millivolts; bool online; } I2c_t;
static bool Adc_Init(void *ctx){ Adc_t *a=ctx; a->ready=true; return true; }
static bool Adc_Read(void *ctx,int32_t *v){ Adc_t *a=ctx; if(!a->ready||a->raw<0||a->raw>4095)return false; *v=(int32_t)((int64_t)a->raw*3300/4095);return true; }
static bool I2c_Init(void *ctx){ I2c_t *i=ctx; i->ready=i->online;return i->ready; }
static bool I2c_Read(void *ctx,int32_t *v){ I2c_t *i=ctx; if(!i->ready||!i->online)return false; *v=i->millivolts;return true; }
static const DriverOps_t adc_ops={Adc_Init,Adc_Read}, i2c_ops={I2c_Init,I2c_Read};
static bool Driver_Init(const Driver_t *d){return d&&d->ops&&d->context&&d->ops->init&&d->ops->init(d->context);}
static bool Driver_Read(const Driver_t *d,int32_t *v)
{
    if(!d||!d->ops||!d->context||!d->ops->read||!v)return false;
    int32_t sample=0; if(!d->ops->read(d->context,&sample))return false; *v=sample;return true;
}
int main(void)
{
    Adc_t a={false,2048}; I2c_t i={false,3300,true}; Driver_t devices[]={{&adc_ops,&a},{&i2c_ops,&i}};
    int32_t v=-1; assert(!Driver_Read(&devices[0],&v)&&v==-1);
    for(size_t j=0;j<2;j++){assert(Driver_Init(&devices[j]));assert(Driver_Read(&devices[j],&v));printf("Device %zu: %" PRId32 " mV\n",j,v);}
    assert(v==3300);i.online=false;assert(!Driver_Read(&devices[1],&v)&&v==3300);
    assert(!Driver_Read(&devices[0],NULL));assert(!Driver_Init(NULL));
    puts("I2C failure: output preserved\nAll checks: PASSED");
}
