#include "common.h"

typedef struct Object {
    u8 pad_00[0x19C];
    s32 unknown_19C;
} Object;

typedef struct Object2 {
    u8 pad_00[0x4];
    s32 unknown_04;
} Object2;

s32 func_0018B740(s32, ...);

extern s32 D_0041E1C8;

void func_00189BA0(Object *arg0, s32 arg1, s32 arg2)
{
    Object2 *var_s0;
    var_s0 = (u8 *)arg0 + 0x19C;
    if (arg2 <= 0x1FFFF) {
        func_0018B740((s32)&D_0041E1C8);
    }
    arg0->unknown_19C = arg1;
    var_s0->unknown_04 = arg2;
}
