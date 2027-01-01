#include "common.h"

s32 func_00188190(void *);
void func_0018B740(s32, ...);
s32 func_0019E1D0(s32, s32);
s32 func_00187CA8(void *);

extern s32 D_0041D850;

s32 func_00187DA0(void *arg0)
{
    s32 stack[16];

    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041D850);
        return 0;
    }
    func_0019E1D0(func_00187CA8(arg0), stack);
    return stack[1] - stack[4];
}
