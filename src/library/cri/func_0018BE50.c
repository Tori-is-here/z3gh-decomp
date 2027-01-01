#include "common.h"

s32 func_00158B70();
s32 func_0018BEB8();
s32 func_0018C0D0(s32);

s32 func_0018BE50(s32 arg0)
{
    s32 temp_v0;
    s32 var_s2;

    var_s2 = 0;
    temp_v0 = func_00158B70();
    if ((temp_v0 == 1) && (func_0018BEB8() != temp_v0)) {
        var_s2 = func_0018C0D0(arg0);
    }
    return var_s2;
}
