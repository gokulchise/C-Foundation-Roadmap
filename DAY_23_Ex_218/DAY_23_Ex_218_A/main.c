#include "check.h"
#include "cal.h"
int main(void)
{
    CHECK(Cal_Apply(100)==105);
    printf("Calibrated=%d; offset=%d\n",Cal_Apply(100),cal_offset);
}
