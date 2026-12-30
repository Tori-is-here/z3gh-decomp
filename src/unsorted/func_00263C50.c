#include "m2c_prelude.h"

s32 create_ordered_resource_record_for_descriptor();
M2C_UNK set_record_word_0x38_to_minus_one();
extern M2C_UNK D_00543410[];

s32 func_00263C50(void *arg0, u8 *arg1)
{
    s32 new_var2;
    u8 *temp_a0;
    s32 temp_s1;
    u8 *temp_v1;
    s32 *new_var;
    temp_v1 = *((u8 **)(arg1 + 0x2C));
    new_var2 = *((s32 *)(temp_v1 + 4));
    temp_s1 = *((s32 *)temp_v1);
    new_var = D_00543410 + *((s32 *)(temp_v1 + 8));
    temp_a0 = (u8 *)(*new_var);
    if (temp_a0 != 0) {
        set_record_word_0x38_to_minus_one(temp_a0);
        *new_var = 0;
    }
    *new_var = create_ordered_resource_record_for_descriptor(temp_s1, 0x10001, new_var2);
    return 1;
}
