#include "common.h"

s32 func_0019F110(void *, s32 *, s32 *);

s32 func_0019EF50(void *arg0, s32 *arg1, s32 *arg2)
{
    s32 var_v0;

    var_v0 = func_0019F110(arg0, arg1, arg2);
    if (var_v0 == 0) {
        return var_v0;
    }
    *arg1 = -2;
    var_v0 = 0;
    *arg2 = 1;
    return var_v0;
}
