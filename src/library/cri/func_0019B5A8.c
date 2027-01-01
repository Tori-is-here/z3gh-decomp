#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
    u8 pad_18[0x20];
    s32 unknown_38;
    u8 pad_3C[0x78];
    s32 unknown_B4;
} Object;

typedef struct Object2 {
    u8 pad_00[0x2A4];
    s32 unknown_2A4;
    u8 pad_2A8[0x18];
    s32 unknown_2C0;
} Object2;

s32 func_0019BBD8(s32);

s32 func_0019B5A8(s32 arg0)
{
    s32 var_v0;
    Object2 *temp_a1;
    Object *temp_a2;

    temp_a2 = arg0 + 0x9A0;
    var_v0 = 1;
    temp_a1 = arg0 + 0xCC0;
    if (temp_a2->unknown_38 == 0) {
        return var_v0;
    }
    if (temp_a2->unknown_14 == 0) {
        return var_v0;
    }
    if (temp_a1->unknown_2A4 != 0) {
        return var_v0;
    }
    if (temp_a1->unknown_2C0 >= temp_a2->unknown_B4) {
        return var_v0;
    }
    var_v0 = func_0019BBD8(arg0) != 0;
    return var_v0;
}
