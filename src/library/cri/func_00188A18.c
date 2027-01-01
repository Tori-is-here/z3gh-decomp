#include "common.h"

typedef struct Object {
    u8 pad_00[0x1D4];
    s32 unknown_1D4;
} Object;

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);

extern s32 D_0041DCE0;

s32 func_00188A18(Object *arg0)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041DCE0);
        return 0;
    }
    return arg0->unknown_1D4;
}
