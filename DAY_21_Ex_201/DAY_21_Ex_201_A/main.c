#include "service.h"
#include "check.h"
static BusStatus mock(void *ctx,uint16_t *out){ *out=3500U; return *(BusStatus *)ctx; }
int main(void)
{
    BusStatus status=BUS_OK; Diagnostic d={0}; uint16_t value=0;
    CHECK(Service_Read(mock,&status,&value,&d)==SERVICE_OK && value==3500U);
    status=BUS_TIMEOUT; CHECK(Service_Read(mock,&status,&value,&d)==SERVICE_UNAVAILABLE);
    CHECK(value==3500U && d.cause==BUS_TIMEOUT && d.failures==1U);
    puts("SERVICE_UNAVAILABLE; cause=BUS_TIMEOUT");
    status=BUS_NACK; CHECK(Service_Read(mock,&status,&value,&d)==SERVICE_UNAVAILABLE && d.cause==BUS_NACK && d.failures==2U);
    CHECK(Service_Read(mock,&status,NULL,&d)==SERVICE_BAD_ARG && d.failures==2U);
    puts("Error mapping and diagnostic retention: PASS"); return 0;
}
