#include "common.h"

extern s8 D_003CA160;

s8 *func_001696F8(void)
{
    s32 i;
    s8 *var_a1;

    var_a1 = 0;
    for (i = 0; i < 13; i++) {
        var_a1 = (*(s8 *)((u8 *)(&D_003CA160) + i * 0x30) == 0) ? ((u8 *)(&D_003CA160) + i * 0x30) : var_a1;
    }
    return var_a1;
}
