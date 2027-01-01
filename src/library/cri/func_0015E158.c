#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
    u8 pad_18[0x40];
    s32 unknown_58;
} Object;

s32 func_0015E158(Object *arg0, s32 arg1)
{
    s32 temp_v0;

    temp_v0 = arg0->unknown_14;
    arg0->unknown_58 = arg1;
    if (temp_v0 < arg1) {
        arg0->unknown_58 = temp_v0;
    }
    return arg0->unknown_58;
}
