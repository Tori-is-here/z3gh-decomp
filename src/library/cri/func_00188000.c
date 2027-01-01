#include "common.h"

s32 func_00188190(void *);
void func_0018B740(s32, ...);
void func_00188070(void *);

extern s32 D_0041D9B0;

s32 func_00188000(void *arg0)
{
    s32 stack[16];

    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041D9B0, stack);
        return -1;
    }
    func_00188070(arg0);
    return stack[10];
}
