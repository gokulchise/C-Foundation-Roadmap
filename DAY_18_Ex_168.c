/* 

Exercise 168 — Typed Command Dispatch Table

Objective: 
	Implement a motor command controller using a function-pointer lookup table instead of a command-selection switch statement.

Input: 
	START, STOP and SPEED commands.



typedef bool (*Handler)(Motor_t *, uint32_t);

static const Handler handlers[] = {
    [CMD_START] = Start,
    [CMD_STOP]  = Stop,
    [CMD_SPEED] = Speed
};

Explanation: 
	- The command identifier selects the appropriate handler through array indexing. 
	- Invalid commands and speed values are rejected before modifying the motor state.

*/


#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <inttypes.h>
#include <assert.h>
typedef struct { bool running; uint32_t speed; } Motor_t;
typedef enum { CMD_START, CMD_STOP, CMD_SPEED, CMD_COUNT } Command_t;
typedef bool (*Handler)(Motor_t *, uint32_t);
static bool Start(Motor_t *m,uint32_t v) { if(v!=0U)return false; m->running=true; return true; }
static bool Stop(Motor_t *m,uint32_t v) { if(v!=0U)return false; m->running=false; m->speed=0; return true; }
static bool Speed(Motor_t *m,uint32_t v) { if(!m->running||v>3000U)return false; m->speed=v; return true; }
static const Handler handlers[]={ [CMD_START]=Start,[CMD_STOP]=Stop,[CMD_SPEED]=Speed };
_Static_assert(sizeof handlers/sizeof handlers[0]==CMD_COUNT,"Table size");
static bool Dispatch(Motor_t *m,Command_t cmd,uint32_t arg)
{
    if (!m || (uintmax_t)cmd>=CMD_COUNT || !handlers[cmd]) return false;
    return handlers[cmd](m,arg);
}
int main(void)
{
    Motor_t motor={0};
    assert(!Dispatch(&motor,CMD_SPEED,1200)); assert(!Dispatch(NULL,CMD_START,0));
    assert(Dispatch(&motor,CMD_START,0)); puts("START: OK");
    assert(Dispatch(&motor,CMD_SPEED,1200)); printf("SPEED: %" PRIu32 " RPM\n",motor.speed);
    assert(!Dispatch(&motor,CMD_SPEED,3001)); assert(motor.speed==1200);
    assert(!Dispatch(&motor,(Command_t)99,0)); assert(!Dispatch(&motor,(Command_t)-1,0));
    assert(Dispatch(&motor,CMD_STOP,0)); assert(!motor.running && motor.speed==0);
    puts("STOP: OK\nInvalid commands rejected\nAll checks: PASSED");
}
