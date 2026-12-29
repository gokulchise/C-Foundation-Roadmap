#include "interface.h"
#include "check.h"
static bool read(void *ctx,uint16_t *v){ (void)ctx; *v=42; return true; }
static bool write(void *ctx,uint16_t v){ (void)ctx; (void)v; return true; }
int main(void)
{
    Ops a={ABI_VERSION,CAP_READ,read,NULL}; CHECK(Interface_Check(&a,CAP_READ));
    CHECK(!Interface_Check(&a,CAP_WRITE)); a.caps|=CAP_WRITE;
    CHECK(!Interface_Check(&a,CAP_WRITE)); a.write=write; CHECK(Interface_Check(&a,CAP_READ|CAP_WRITE));
    a.version=2U; CHECK(!Interface_Check(&a,CAP_READ)); CHECK(!Interface_Check(NULL,CAP_READ));
    puts("Version/capability/callback checks: PASS"); return 0;
}
