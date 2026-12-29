#ifndef MOTOR_H
#define MOTOR_H
#include <stdbool.h>
typedef enum { IDLE,RUNNING,FAULT,STATE_COUNT } State;
typedef enum { START,STOP,TRIP,RESET,EVENT_COUNT } Event;
bool Motor_Transition(State *s,Event e);
#endif
