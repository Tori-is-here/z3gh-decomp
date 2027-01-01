#include "common.h"

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);
s32 func_00188E28(void *);
void func_00188E50(s32, void *, s32 *);
void func_001A3F00(void *, u32 *, s32);

extern s32 D_0041E858;
extern s32 D_0041E890;

void func_0018C4C0(void *arg0, s32 *arg1, s32 arg2)
{
    s32 stack[36];
    s32 temp_s0;

    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041E858);
        return;
    }
    if (*arg1 == 0) {
        func_0018B740((s32)&D_0041E890);
        return;
    }
    temp_s0 = func_00188E28(arg0);
    func_00188E50(arg0, arg1, stack);
    func_001A3F00(temp_s0, (u32 *)stack, arg2);
}
