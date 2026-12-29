#include "motor.h"
#include <stdint.h>
bool Motor_Transition(State *s,Event e)
{
    if(!s || (uintmax_t)*s>=STATE_COUNT || (uintmax_t)e>=EVENT_COUNT) return false;
    if(e==TRIP){ *s=FAULT; return true; }
    switch(*s){
        case IDLE: if(e==START){ *s=RUNNING; return true; } break;
        case RUNNING: if(e==STOP){ *s=IDLE; return true; } break;
        case FAULT: if(e==RESET){ *s=IDLE; return true; } break;
        default: break;
    }
    return false;
}
