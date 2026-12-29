/* 

Exercise 170 — Table-Driven State Machine with Action Callbacks

Objective: 
	Implement a motor controller using a state-transition table containing function pointers.


typedef struct
{
    State_t next;
    Action action;

} Transition_t;


Explanation: 
	The current state and incoming event select both the next state and the action function.
	
Current state	Event	Next state
IDLE			START	RUNNING
RUNNING			STOP	IDLE
RUNNING			TRIP	FAULT
IDLE			TRIP	FAULT
FAULT			RESET	IDLE


*/


#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>
typedef enum { IDLE,RUNNING,FAULT,STATE_COUNT } State_t;
typedef enum { START,STOP,TRIP,RESET,EVENT_COUNT } Event_t;
typedef struct { State_t state; bool motor; bool alarm; } Controller_t;
typedef void (*Action)(Controller_t *);
typedef struct { State_t next; Action action; } Transition_t;
static void Run(Controller_t *c){c->motor=true;c->alarm=false;}
static void Idle(Controller_t *c){c->motor=false;c->alarm=false;}
static void Trip(Controller_t *c){c->motor=false;c->alarm=true;}
static const Transition_t table[STATE_COUNT][EVENT_COUNT]={
    [IDLE]={[START]={RUNNING,Run},[TRIP]={FAULT,Trip}},
    [RUNNING]={[STOP]={IDLE,Idle},[TRIP]={FAULT,Trip}},
    [FAULT]={[RESET]={IDLE,Idle}}
};
static bool Dispatch(Controller_t *c,Event_t e)
{
    if(!c||(uintmax_t)c->state>=STATE_COUNT||(uintmax_t)e>=EVENT_COUNT)return false;
    const Transition_t *t=&table[c->state][e];if(!t->action)return false;
    t->action(c);c->state=t->next;return true;
}
int main(void)
{
    Controller_t c={IDLE,false,false};
    assert(Dispatch(&c,START)&&c.state==RUNNING&&c.motor);puts("IDLE -> RUNNING");
    assert(Dispatch(&c,TRIP)&&c.state==FAULT&&!c.motor&&c.alarm);puts("RUNNING -> FAULT");
    assert(!Dispatch(&c,START)&&c.state==FAULT);puts("START rejected while faulted");
    assert(Dispatch(&c,RESET)&&c.state==IDLE&&!c.alarm);puts("FAULT -> IDLE");
    assert(Dispatch(&c,START));assert(Dispatch(&c,STOP)&&c.state==IDLE&&!c.motor);
    assert(!Dispatch(&c,(Event_t)99));assert(!Dispatch(NULL,START));
    puts("All checks: PASSED");
}
