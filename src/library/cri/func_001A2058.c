#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
} Object;

s32 func_001A31C8(s32);
s32 func_001A2948(void *, s32);
s32 func_001A3148(s32, void *);
s32 func_001A3188(s32, void *);

s32 func_001A2058(Object *arg0, s32 arg1, s32 *arg2)
{
    s32 temp_s0;
    s32 temp_v0;
    s32 var_v0;
    s32 var_v0_2;

    var_v0 = 0;
    temp_s0 = arg1 & 0xFF;
    if (arg0->unknown_0C < 0x6E) {
        return var_v0;
    }
    temp_v0 = func_001A31C8(temp_s0);
    if (temp_v0 != 0xC0) {
        if (temp_v0 == 0xE0) {
            goto block_7;
        }
        return 0;
    }
    var_v0 = func_001A2948(arg0, temp_s0);
    if (var_v0 == 0) {
        return var_v0;
    }
    var_v0_2 = func_001A3148(temp_s0, var_v0);
    *arg2 = var_v0_2;
    var_v0 = 1;
    return var_v0;
block_7:
    var_v0 = func_001A2948(arg0, temp_s0);
    if (var_v0 == 0) {
        return var_v0;
    }
    var_v0_2 = func_001A3188(temp_s0, var_v0);
    *arg2 = var_v0_2;
    var_v0 = 1;
    return var_v0;
}
