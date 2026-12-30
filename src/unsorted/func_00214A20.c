#include "m2c_prelude.h"

M2C_UNK func_00211BC0();
M2C_UNK release_pool_block();
M2C_UNK set_record_word_0x38_to_minus_one();
extern M2C_UNK D_0051E750[];

void func_00214A20(u8 *arg0)
{
    s16 temp_a1;
    s8 *new_var;
    u8 *temp_a0;
    s8 *new_var3;
    u8 *temp_a0_2;
    u8 *temp_s2;
    new_var3 = arg0 + 0x20;
    new_var3 = new_var3 + 0x46;
    temp_a1 = *((s16 *)(arg0 + 0x66));
    temp_a0 = (u8 *)(*((s32 *)(arg0 + 0x10)));
    temp_s2 = (temp_s2 = D_0051E750) + temp_a1 * 0x2140;
    if (temp_a0 != 0) {
        set_record_word_0x38_to_minus_one(temp_a0, temp_a1);
        *((s32 *)(arg0 + 0x10)) = 0;
    }
    temp_a0_2 = (u8 *)(*((s32 *)(temp_s2 + 0x9C)));
    new_var = temp_s2;
    if (temp_a0_2 != 0) {
        release_pool_block(temp_a0_2);
        *((s32 *)(new_var + 0x9C)) = 0;
    }
    func_00211BC0(*((s16 *)new_var3));
}
