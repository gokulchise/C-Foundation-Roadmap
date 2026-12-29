#include "check.h"
#include <stdbool.h>
#include <math.h>
#include <float.h>
bool Nearly(double a,double b,double abs_tol,double rel_tol)
{
    if(!isfinite(a)||!isfinite(b)||!isfinite(abs_tol)||!isfinite(rel_tol)||abs_tol<0||rel_tol<0)return false;
    if(a==b)return true;
    double scale=fmax(fabs(a),fabs(b));
    double diff=fabs(a-b);
    return diff<=abs_tol||fabs(a/scale-b/scale)<=rel_tol;
}
int main(void)
{
    CHECK(Nearly(0.1+0.2,0.3,1e-12,1e-9));
    CHECK(Nearly(0,1e-10,1e-9,0));
    CHECK(Nearly(1000000,1000001,0,2e-6));
    CHECK(!Nearly(DBL_MAX,-DBL_MAX,0,0.1));
    CHECK(!Nearly(NAN,0,1,1));
    CHECK(!Nearly(1,1,-1,0));
    puts("Absolute, relative, extreme and invalid comparisons PASS");
}
