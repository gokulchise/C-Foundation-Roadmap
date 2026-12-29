#include "motor.h"
#include "check.h"
int main(void)
{
    /* -1 means rejected; next state must remain unchanged. */
    static const int expected[STATE_COUNT][EVENT_COUNT]={
        {RUNNING,-1,FAULT,-1}, {-1,IDLE,FAULT,-1}, {-1,-1,FAULT,IDLE}
    };
    for(int s=0;s<STATE_COUNT;++s) for(int e=0;e<EVENT_COUNT;++e){
        State state=(State)s; int next=expected[s][e]; bool ok=Motor_Transition(&state,(Event)e);
        CHECK(ok==(next>=0)); CHECK(state==(State)(next>=0?next:s));
    }
    State s=IDLE; CHECK(!Motor_Transition(&s,EVENT_COUNT) && s==IDLE);
    CHECK(!Motor_Transition(NULL,START)); s=STATE_COUNT; CHECK(!Motor_Transition(&s,START));
    puts("12 state/event combinations and invalid inputs: PASS"); return 0;
}
