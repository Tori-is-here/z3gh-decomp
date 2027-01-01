#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C];
    u8 unknown_1C;
} Object;

typedef struct Object2 {
    u8 pad_00[0x1];
    u8 unknown_01;
    u8 unknown_02;
} Object2;

s32 func_001A2948(void *, s32);
s32 func_001A31C8(s32);

s32 func_001A2C30(void *arg0, s32 arg1, s32 *arg2, s32 *arg3)
{
    s32 temp_s0;
    Object *temp_s1;
    s32 var_v0;
    u8 temp_a0;
    u8 temp_v1;
    Object2 *temp_a1;

    temp_s0 = arg1 & 0xFF;
    temp_s1 = func_001A2948(arg0, temp_s0);
    if (temp_s1 == 0) {
        return 0;
    }
    if (func_001A31C8(temp_s0) != 0xE0) {
        return 0;
    }
    temp_a1 = (u8 *)temp_s1 + 0x1C;
    var_v0 = 1;
    temp_a0 = temp_s1->unknown_1C;
    *arg2 = temp_a0;
    *arg2 = (temp_a0 * 0x10) | (temp_a1->unknown_01 >> 4);
    temp_v1 = temp_a1->unknown_01;
    *arg3 = temp_v1;
    *arg3 = ((temp_v1 << 8) | temp_a1->unknown_02) & 0xFFF;
    return var_v0;
}
