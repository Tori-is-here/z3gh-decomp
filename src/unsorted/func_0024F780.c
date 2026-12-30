#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_00427A64;

typedef struct {
    s8 pad_0[0x8];
    u8 *unk_8;
    s8 pad_C[0x44];
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
} S_arg0;

void func_0024F780(S_arg0 *arg0)
{
    s8 *new_var2;
    unsigned int new_var4;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 var_s2;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s1;
    s32 *new_var3;
    temp_s0 = *((s32 *)(arg0->unk_8 + 0x1350));
    if (((void *)(*((s32 *)(((s8 *)(new_var3 = arg0)) + 0x54)))) != 0) {
        set_record_word_0x38_to_minus_one(arg0->unk_54);
        *((s32 *)(((s8 *)new_var3) + 0x54)) = 0;
    }
    new_var3 = (new_var2 = arg0) + 0x58;
    temp_a0_2 = *new_var3;
    if (((void *)temp_a0_2) != 0) {
        set_record_word_0x38_to_minus_one(temp_a0_2);
        arg0->unk_58 = 0;
    }
    temp_s0_2 = temp_s0 * 0x10;
    var_s2 = 0;
    var_s1 = 0;
    do {
        temp_a0_2 = temp_s0_2 + D_00427A64;
        temp_a0_3 = *((s32 *)(temp_a0_2 + var_s1 + 0x34));
        if (((void *)temp_a0_3) != 0) {
            retire_tcb_record(temp_a0_3);
        }
        var_s2 += 1;
        *((s32 *)(temp_s0_2 + D_00427A64 + (new_var4 = var_s1) + 0x34)) = 0;
        temp_a0_2 = temp_s0_2 + D_00427A64;
        *((s32 *)(temp_a0_2 + var_s1 + 0x54)) = 0;
        var_s1 += 4;
    } while (var_s2 < 4);
    temp_a0_4 = arg0->unk_50;
    if (temp_a0_4 == 0) {
        return;
    }
    retire_tcb_record(temp_a0_4);
    arg0->unk_50 = 0;
}
