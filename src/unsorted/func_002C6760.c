#include "m2c_prelude.h"

M2C_UNK func_002C5FB0();
M2C_UNK set_record_word_0x38_to_minus_one();
extern u8 *D_00427D24;

void func_002C6760(u8 *arg0)
{
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    temp_a0 = *((s32 *)(arg0 + 0x14));
    switch (temp_a0) {
    case 0:
        temp_a0_2 = *((s32 *)(D_00427D24 + 0x1B8));
        if (temp_a0_2 != 0) {
            set_record_word_0x38_to_minus_one(temp_a0_2);
            *((s32 *)(D_00427D24 + 0x1B8)) = 0;
        }
        *((s16 *)(arg0 + 0x2A)) = 0x9;
        *((s16 *)(arg0 + 0x2C)) = 0;
        *((s32 *)(arg0 + 0x24)) = 0x400010;
        func_002C5FB0(D_00427D24 + 0x1B8, arg0);
        break;

    case 1:
        temp_a0_3 = *((s32 *)(D_00427D24 + 0x1B8));
        if (temp_a0_3 != 0) {
            set_record_word_0x38_to_minus_one(temp_a0_3);
            *((s32 *)(D_00427D24 + 0x1B8)) = 0;
        }
    }
}
