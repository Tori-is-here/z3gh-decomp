#include "m2c_prelude.h"

s32 create_ordered_resource_record_with_children();
M2C_UNK set_record_word_0x38_to_minus_one();
extern u8 *D_00427A54;
extern u8 *D_00427D24;
extern u8 *D_00571880[];

void func_002C6DA0(s32 arg0)
{
    s32 temp_a0;
    u8 *temp_a2;
    u8 *temp_a1;
    u8 *temp_s0;
    temp_a0 = *((s32 *)(D_00427D24 + 0x1A8));
    temp_s0 = D_00427A54;
    if (((void *)temp_a0) != 0) {
        set_record_word_0x38_to_minus_one(temp_a0);
        *((s32 *)(D_00427D24 + 0x1A8)) = 0;
    }
    temp_a2 = *((u8 **)(D_00571880[0] + *((s32 *)(D_00571880[0] + 0xC)) + 0x24));
    temp_a1 = *((u8 **)(temp_a2 + 0x28));
    *((s32 *)(temp_a2 + 0xA4)) = *((s16 *)(temp_s0 + 0x34)) * 2 + 0x1A;
    *((s32 *)(temp_a1 + 0xA4)) = *((s16 *)(temp_s0 + 0x34)) * 2 + 0x1A;
    switch (arg0) {
    case 11:

    case 10:
        *((s32 *)(temp_a2 + 0x5C)) = 0x41700000;
        *((s32 *)(temp_a2 + 0xA0)) = 0;
        *((s32 *)(temp_a1 + 0x5C)) = 0x40E00000;
        *((s32 *)(temp_a1 + 0xA0)) = 1;
        break;

    case 12:
        *((s32 *)(temp_a2 + 0x5C)) = 0x41B00000;
        *((s32 *)(temp_a2 + 0xA0)) = 0;
        *((s32 *)(temp_a1 + 0x5C)) = 0x41800000;
        *((s32 *)(temp_a1 + 0xA0)) = 1;
        break;

    case 13:
        *((s32 *)(temp_a2 + 0x5C)) = 0x41A00000;
        *((s32 *)(temp_a2 + 0xA0)) = 0;
        *((s32 *)(temp_a1 + 0x5C)) = 0x41400000;
        *((s32 *)(temp_a1 + 0xA0)) = 2;
        break;

    default:
        *((s32 *)(temp_a2 + 0x5C)) = 0;
        *((s32 *)(temp_a2 + 0xA0)) = 0;
        *((s32 *)(temp_a1 + 0x5C)) = 0;
        *((s32 *)(temp_a1 + 0xA0)) = 1;
        break;
    }

    temp_a0 = create_ordered_resource_record_with_children(D_00571880[0], 0x400020, 0);
    *((s32 *)(D_00427D24 + 0x1A8)) = temp_a0;
}
