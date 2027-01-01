#include "common.h"

extern s8 D_003B8910;

s8 *func_001563F8(void)
{
    s32 var_a1;
    s8 *temp_v0;
    s8 *var_a3;

    var_a3 = NULL;
    var_a1 = 0;
    if (D_003B8910 == 0) {
        var_a3 = &D_003B8910;
    } else {
    loop_2:
        var_a1 += 1;
        if (var_a1 < 0x10) {
            temp_v0 = (var_a1 * 0x44) + &D_003B8910;
            if (*temp_v0 == 0) {
                var_a3 = temp_v0;
            } else {
                goto loop_2;
            }
        }
    }
    return var_a3;
}
