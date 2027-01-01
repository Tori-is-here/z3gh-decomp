#include "common.h"

typedef struct Object {
    u8 pad_00[0x1B8];
    s32 unknown_1B8;
    u8 pad_1BC[0x4];
    s32 unknown_1C0;
    s32 unknown_1C4;
    s32 unknown_1C8;
    s32 unknown_1CC;
} Object;

s32 func_001572C0(s32, s32, s32, s32, s32, s32);
s32 func_0018B740(s32, ...);

extern s32 D_0041D6F0;

void func_00186E28(Object *arg0, s32 arg1, s32 arg2)
{
    s32 stack[4];

    if (func_001572C0(arg1, arg2, arg0->unknown_1B8, stack, &stack[1], &stack[2]) == 0) {
        arg0->unknown_1C4 = stack[0];
        arg0->unknown_1C8 = stack[1];
        arg0->unknown_1CC = stack[2];
        arg0->unknown_1C0 = 1;
        return;
    }
    func_0018B740((s32)&D_0041D6F0);
}
