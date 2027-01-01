#include "common.h"

void func_001655B0(void)
{
    s32 var_v0;

    var_v0 = 0x3FFF;
loop_1:
    var_v0 -= 0x20;
    if (var_v0 >= 0) {
        goto loop_1;
    }
}
