#include "classify.h"
Class Classify(int32_t v)
{
    if(v<0) return LOW;
#ifdef MUTANT
    if(v>=100) return HIGH;
#else
    if(v>100) return HIGH;
#endif
    return NORMAL;
}
