#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
} Object;

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);
s32 func_0019E1D0(s32, s32);
s32 func_00187CA8(void *);
s32 func_00187D38(s32);
s32 func_00187DA0(void *);
s32 func_001856E8(void *);
s32 func_00188950(void *);

extern s32 D_0041DD10;

void func_00188A58(void *arg0, Object *arg1)
{
    s32 stack[16];
    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041DD10);
        return;
    }
    func_0019E1D0(func_00187CA8(arg0), stack);
    arg1->unknown_00 = func_00187D38(arg0);
    arg1->unknown_04 = func_00187DA0(arg0);
    arg1->unknown_08 = func_001856E8(arg0);
    arg1->unknown_0C = func_00188950(arg0);
    arg1->unknown_10 = stack[8];
}
