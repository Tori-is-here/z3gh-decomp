#include "common.h"

typedef struct Object {
    u8 pad_00[0x200];
    s32 unknown_200;
    u8 pad_204[0xC];
    s32 unknown_210;
} Object;

s32 func_0018B740(s32, ...);
s32 func_001849D8(s32, s32);
s32 func_00184A10(s32);
s32 func_00184B38(void *);

extern s32 D_0041CFE0;

s32 func_00184938(Object *arg0, s32 arg1)
{
    s32 var_v0;
    s32 var_v0_2;

    if (arg0->unknown_210 >= 0x20) {
        func_0018B740((s32)&D_0041CFE0);
        return 0;
    }
    var_v0 = 0;
    if (arg1 >= 0) {
        if (arg0->unknown_200 != 0) {
            var_v0_2 = func_001849D8(arg0, arg1);
        } else {
            var_v0_2 = func_00184A10(arg1);
        }
        if (var_v0_2 != 0) {
            (*(s32 *)((u8 *)((arg0->unknown_210 * 4) + (u8 *)arg0) + 0x214)) = var_v0_2;
            func_00184B38(arg0);
        }
        var_v0 = var_v0_2;
    }
    return var_v0;
}
