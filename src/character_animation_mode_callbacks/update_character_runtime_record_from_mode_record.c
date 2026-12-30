#include "m2c_prelude.h"

M2C_UNK func_00244F20();
M2C_UNK func_002457E0();
M2C_UNK set_record_word_0x38_to_minus_one();
extern s32 D_00427A54;

void update_character_runtime_record_from_mode_record(u8 *arg0)
{
    s32 temp_a0;
    unsigned long new_var;
    s32 temp_a0_2;
    u8 *temp_a0_3;
    int temp_s1;
    u8 *temp_s0_2;
    temp_s0_2 = arg0;
    temp_a0 = *((s64 *)(temp_s0_2 + 0x24));
    if (temp_a0 != 0) {
        temp_s1 = *((s32 *)(temp_s0_2 + 0x20));
        temp_s0_2 = (unsigned char *)(D_00427A54 + (temp_s1 << 7));
        func_00244F20(temp_s1, 3);
        temp_a0 = *((s32 *)(temp_s0_2 + 0x4C));
        if (temp_a0 != 0) {
            set_record_word_0x38_to_minus_one(temp_a0);
            *((s32 *)(temp_s0_2 + 0x4C)) = 0;
        }
        *(temp_s0_2 + 0x3E) = *(((s8 *)temp_s0_2) + 0x39);
        *(temp_s0_2 + 0x3F) = *(((s8 *)temp_s0_2) + 0x3B);
        func_002457E0(temp_s1, 1);
    } else {
        temp_a0_2 = *((s32 *)(temp_s0_2 + 0x20));
        temp_s0_2 = (unsigned char *)(D_00427A54 + (temp_a0_2 << 7));
        func_00244F20(temp_a0_2, 3);
        temp_a0_3 = (u8 *)(*((s32 *)(temp_s0_2 + 0x4C)));
        new_var = 0x4C;
        if (temp_a0_3 != 0) {
            set_record_word_0x38_to_minus_one(temp_a0_3);
            *((s32 *)(temp_s0_2 + new_var)) = 0;
        }
        *(temp_s0_2 + 0x3E) = *(((s8 *)temp_s0_2) + 0x39);
        *(temp_s0_2 + 0x3F) = *(((s8 *)temp_s0_2) + 0x3B);
    }
}
