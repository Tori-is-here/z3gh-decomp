#include "m2c_prelude.h"

extern u8 *D_0042839C;

s32 func_00274120(void)
{
    s32 temp_a0;
    s32 var_t2;
    s32 var_t1;
    s32 temp_a0_2;
    s32 temp_a3;
    s32 var_a0;
    u32 *temp_a2;
    u8 *var_v1;
    s8 *new_var2;
    var_t1 = 0x2F;
    temp_a3 = *((s32 *)(((s8 *)D_0042839C) + 0x50));
    temp_a2 = D_0042839C + 0x5DC;
    var_t2 = *((s32 *)(D_0042839C + 0x698));
    temp_a0 = *(temp_a2 + temp_a3);
    if (temp_a0 < *((s32 *)(D_0042839C + 0x4C)) + *((s32 *)(D_0042839C + 0x48))) {
        var_t2 = temp_a0;
        var_t1 = temp_a3;
    } else {
        var_a0 = temp_a3 - 1;
        if (var_a0 >= 0) {
            var_v1 = D_0042839C + var_a0 * 4;
        loop_5:
            if (*((s32 *)(var_v1 + 0x5DC)) >= 0) {
                var_t2 = *(temp_a2 + var_a0);
                var_t1 = var_a0;
            } else {
                var_a0 -= 1;
                var_v1 -= 4;
                if (var_a0 >= 0) {
                    goto loop_5;
                }
            }
        }
    }
    if (var_t2 >= 0) {
        *((s32 *)(((s8 *)D_0042839C) + 0x50)) = var_t1;
        temp_a0_2 = *((s32 *)(D_0042839C + 0x58));
        if (temp_a0_2 < var_t2 + 9) {
            *((s32 *)(D_0042839C + 0x4C)) = temp_a0_2 - 9;
            *((s32 *)(D_0042839C + 0x48)) = var_t2 - *((s32 *)(D_0042839C + 0x4C));
        } else {
            *((s32 *)(D_0042839C + 0x4C)) = var_t2;
            new_var2 = D_0042839C + 0x48;
            *((s32 *)new_var2) = 0;
        }
        return 1;
    }
    return 0;
}
