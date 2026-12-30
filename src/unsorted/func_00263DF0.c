#include "m2c_prelude.h"

s32 create_ordered_resource_record_with_children();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_00543410[];

void func_00263DF0(s32 arg0, s32 arg1, s32 arg2)
{
    s32 *temp_s0;
    u8 *temp_a0;
    temp_s0 = &D_00543410[arg1];
    temp_a0 = (u8 *)(*temp_s0);
    if (temp_a0 != 0) {
        set_record_word_0x38_to_minus_one(temp_a0);
        *temp_s0 = 0;
    }
    *temp_s0 = create_ordered_resource_record_with_children(arg0, 0x10001, arg2);
}
