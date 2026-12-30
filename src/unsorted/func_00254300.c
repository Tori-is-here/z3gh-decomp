#include "m2c_prelude.h"

M2C_UNK retire_tcb_record();
M2C_UNK set_record_word_0x38_to_minus_one();

void func_00254300(void *arg0)
{
    u8 *temp_a0;
    s8 *new_var;
    temp_a0 = (u8 *)(*((s32 *)(((s8 *)arg0) + 0x54)));
    new_var = arg0;
    if (0 != temp_a0) {
        set_record_word_0x38_to_minus_one(temp_a0);
        *((s32 *)(0x54 + new_var)) = 0;
    }
    if (0 == *((s32 *)(new_var + 0x50))) {
        return;
    }
    retire_tcb_record(*((s32 *)(new_var + 0x50)));
    *((s32 *)(((s8 *)arg0) + 0x50)) = 0;
}
