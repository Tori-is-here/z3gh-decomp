#include "common.h"

s32 func_00158B70(void);
s32 func_0018BED8();

s32 func_0018BD88(s32 arg0)
{
    s32 var_a1;

    var_a1 = 0;
    if (func_00158B70() == 1) {
        var_a1 = func_0018BED8(arg0);
    }
    return var_a1;
}
