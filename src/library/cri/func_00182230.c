#include "common.h"

extern s32 D_00439534;

s32 func_00182230(s32 arg0)
{
    s32 var_a0;

    var_a0 = arg0;
    if (D_00439534 != 0) {
        var_a0 |= 0x02000000;
    }
    return var_a0;
}
