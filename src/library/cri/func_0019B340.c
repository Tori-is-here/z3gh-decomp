#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
    s32 unknown_18;
    u8 pad_1C[0x20];
    s32 unknown_3C;
} Object;

void func_0019DF20(s32, s32, s32);

void func_0019B340(s32 arg0)
{
    Object *temp_s0;

    temp_s0 = arg0 + 0x9A0;
    if (!((temp_s0->unknown_18 != 0) || (temp_s0->unknown_3C != 2))) {
        func_0019DF20(arg0, 0xF, 1);
    }
    if (temp_s0->unknown_14 != 0) {
        return;
    }
    if (temp_s0->unknown_3C == 1) {
        func_0019DF20(arg0, 0xF, 2);
        return;
    }
}
