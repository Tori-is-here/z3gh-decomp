#include "common.h"

typedef struct Object {
    u8 pad_00[0x1F];
    u8 unknown_1F;
} Object;

s32 func_001A2948(void *, s32);
s32 func_001A31C8(s32);
s32 func_001A30D8(s32);

s32 func_001A2CD8(void *arg0, s32 arg1, s32 *arg2)
{
    s32 temp_s0;
    Object *temp_s1;
    s32 var_v0;

    temp_s0 = arg1 & 0xFF;
    temp_s1 = func_001A2948(arg0, temp_s0);
    if (temp_s1 == 0) {
        return 0;
    }
    if (func_001A31C8(temp_s0) != 0xE0) {
        return 0;
    }
    *arg2 = func_001A30D8(temp_s1->unknown_1F);
    var_v0 = 1;
    return var_v0;
}
