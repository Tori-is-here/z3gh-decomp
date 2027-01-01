#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
    u8 pad_0C[0x40];
    s32 unknown_4C;
    u8 pad_50[0x28];
    s32 unknown_78;
} Object;

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);
s32 func_0016AE58(s32, s32);

extern s32 D_0041E3A0;
extern s32 D_0041E3D0;
extern s32 D_0041E400;

void func_0018A490(Object *arg0, s32 arg1)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041E3A0);
        return;
    }
    if (arg1 == 0) {
        func_0018B740((s32)&D_0041E3D0);
        return;
    }
    if (func_0016AE58(arg0->unknown_4C, arg1) < 0) {
        arg0->unknown_08 = 4;
        func_0018B740((s32)&D_0041E400, arg1);
        return;
    }
    arg0->unknown_78 = (s32)(arg0->unknown_78 + 1);
}
