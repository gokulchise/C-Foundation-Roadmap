#include "check.h"
#define SCALE 4U
#define CONVERT(x) ((x) * SCALE)
int main(void)
{
    unsigned value=125U;
    CHECK(CONVERT(value)==500U);
    printf("Scaled=%u\n",CONVERT(value));
}
