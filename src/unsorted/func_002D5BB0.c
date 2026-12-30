#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
extern s32 D_00576740[4];

void func_002D5BB0(void)
{
    u8 *temp_a0;
    s32 var_s1;
    s32 *var_s0;
    var_s1 = 0;
    var_s0 = D_00576740;
    do {
        temp_a0 = (u8 *)(*var_s0);
        if (temp_a0 != 0) {
            retire_tcb_record(temp_a0);
        }
        var_s1 += 1;
        *var_s0 = 0;
        var_s0++;
    } while (var_s1 < 4);
}
