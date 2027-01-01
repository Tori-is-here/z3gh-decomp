#include "common.h"

typedef struct Object {
    u8 pad_00[0x58];
    s32 unknown_58;
} Object;

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);

extern s32 D_0041D010;

void func_00184B60(Object *arg0, s32 arg1)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041D010);
        return;
    }
    arg0->unknown_58 = arg1;
}
