#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} Object;

s32 func_00168DA8(s32, s32, s32, s32, s32);
s32 func_00168BF8(s32, s32, s32, s32);

s32 func_0015ED30(Object *arg0, s32 arg1, s32 arg2)
{
    s32 var_s0;

    var_s0 = 0;
    if (arg0 != NULL) {
        var_s0 = func_00168DA8(arg1, arg2, arg0->unknown_08, arg0->unknown_0C, arg0->unknown_04);
    } else {
        func_00168BF8((s32)arg0, 0, 0, 0);
    }
    return var_s0;
}
