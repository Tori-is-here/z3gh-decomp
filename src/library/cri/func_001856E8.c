#include "common.h"

typedef struct Object {
    u8 pad_00[0x88];
    s32 unknown_88;
} Object;

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);

extern s32 D_0041D1E8;

s32 func_001856E8(Object *arg0)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041D1E8);
        return 0;
    }
    return arg0->unknown_88;
}
