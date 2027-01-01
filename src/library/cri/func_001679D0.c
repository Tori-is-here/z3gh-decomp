#include "common.h"

extern s8 D_003C92D0;

s8 *func_001679D0(void)
{
    s32 i;
    s8 *var_a1;

    var_a1 = 0;
    for (i = 0; i < 40; i++) {
        var_a1 = (*(s8 *)((u8 *)(&D_003C92D0) + i * 0x48) == 0) ? ((u8 *)(&D_003C92D0) + i * 0x48) : var_a1;
    }
    return var_a1;
}
