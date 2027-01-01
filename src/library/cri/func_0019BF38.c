#include "common.h"

extern s32 D_003DEAE4;

s32 func_0019BF38(void)
{
    s32 *var_a2;
    s32 temp_v1;
    s32 var_a1;
    s32 var_v0;

    var_a1 = 0;
    var_a2 = &D_003DEAE4;
    do {
        temp_v1 = *var_a2;
        var_a2 = (s32 *)((u8 *)var_a2 + 4);
        var_v0 = var_a1;
        var_a1 += 1;
        if (temp_v1 == 0) {
            return var_v0;
        }
    } while (var_a1 < 8);
    return -1;
}
