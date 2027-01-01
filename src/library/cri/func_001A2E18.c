#include "common.h"

typedef struct Object {
    u8 pad_00[0x23];
    u8 unknown_23;
} Object;

s32 func_001A2948(void *, s32);
s32 func_001A3188(s32, void *);

s32 func_001A2E18(void *arg0, s32 arg1, s32 *arg2)
{
    s32 temp_s0;
    Object *temp_s1;
    s32 var_v0;

    temp_s0 = arg1 & 0xFF;
    temp_s1 = func_001A2948(arg0, temp_s0);
    if (temp_s1 == 0) {
        return 0;
    }
    var_v0 = func_001A3188(temp_s0, temp_s1);
    if (var_v0 == 0) {
        return 0;
    }
    var_v0 = 1;
    *arg2 = temp_s1->unknown_23 & 1;
    return var_v0;
}
