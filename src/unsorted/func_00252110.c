#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
M2C_UNK set_record_word_0x38_to_minus_one();

void func_00252110(void *arg0)
{
    s8 *new_var;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    new_var = arg0;
    temp_a0 = *((s32 *)(new_var + 0x54));
    if (((void *)temp_a0) != 0) {
        set_record_word_0x38_to_minus_one(temp_a0);
        *((s32 *)(new_var + 0x54)) = 0;
    }
    temp_a0_2 = *((s32 *)(new_var + 0x58));
    if (((void *)temp_a0_2) != 0) {
        set_record_word_0x38_to_minus_one(temp_a0_2);
        *((s32 *)(new_var + 0x58)) = 0;
    }
    temp_a0_3 = *((s32 *)(new_var + 0x50));
    if (temp_a0_3 == 0) {
        return;
    }
    retire_tcb_record(temp_a0_3);
    *((s32 *)(new_var + 0x50)) = 0;
}
