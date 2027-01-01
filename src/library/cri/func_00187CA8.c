#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);

extern s32 D_0041D7C0;

s32 func_00187CA8(Object *arg0)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041D7C0);
        return 0;
    }
    return arg0->unknown_40;
}
