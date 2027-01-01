#include "common.h"

s32 func_00188190(void *);
void func_0018B740(s32, ...);
void func_00188058(void *);

extern s32 D_0041DB20;

s32 func_00188570(void *arg0)
{
    s32 stack[16];

    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041DB20, stack);
        return 0;
    }
    func_00188058(arg0);
    return stack[0];
}
