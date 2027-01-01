#include "common.h"

typedef struct Object {
    u8 pad_00[0x19];
    u8 unknown_19;
    u8 unknown_1A;
} Object;

s32 func_001A2948(void *, s32);
s32 func_001A31C8(s32);

s32 func_001A2A08(void *arg0, s32 arg1, s32 *arg2)
{
    s32 temp_s0;
    Object *temp_s1;
    s32 var_v0;

    temp_s0 = arg1 & 0xFF;
    var_v0 = func_001A2948(arg0, temp_s0);
    temp_s1 = var_v0;
    if (temp_s1 == 0) {
        return var_v0;
    }
    if (func_001A31C8(temp_s0) != 0xC0) {
        return 0;
    }
    var_v0 = 0;
    if (temp_s1->unknown_19 != 1) {
        return var_v0;
    }
    var_v0 = 1;
    *arg2 = temp_s1->unknown_1A;
    return var_v0;
}
