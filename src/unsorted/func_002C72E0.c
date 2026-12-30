#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
M2C_UNK set_record_word_0x38_to_minus_one();
extern u8 *D_00427D24;

void func_002C72E0(s32 arg1)
{
    u8 *temp_a0;
    u8 *temp_a0_2;
    s32 var_a1;
    s32 var_s1;
    s32 var_s0;
    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_a0 = (u8 *)(*((s32 *)(((s8 *)(D_00427D24 + var_s0)) + 0x160)));
        if (temp_a0 != 0) {
            set_record_word_0x38_to_minus_one(temp_a0, var_a1);
            *((s32 *)(((s8 *)(D_00427D24 + var_s0)) + 0x160)) = 0;
        }
        var_s1 += 1;
        var_a1 = -1;
        *((s32 *)(((s8 *)(D_00427D24 + var_s0)) + 0x180)) = -1;
        var_s0 += 4;
    } while (var_s1 < 8);
    temp_a0_2 = (u8 *)(*((s32 *)(((s8 *)D_00427D24) + 0x1B0)));
    if (temp_a0_2 == 0) {
        return;
    }
    retire_tcb_record(temp_a0_2, -1);
    var_a1 = arg1;
    *((s32 *)(((s8 *)D_00427D24) + 0x1B0)) = 0;
}
