#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);
s32 func_0019ACD0(s32, s32);

extern s32 D_0041D8C8;
extern s32 D_0041D8F8;

void func_00187EA8(Object *arg0, s32 arg1)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041D8C8, arg1);
        return;
    }
    if (func_0019ACD0(arg0->unknown_40, arg1) != 0) {
        func_0018B740((s32)&D_0041D8F8);
        return;
    }
}
