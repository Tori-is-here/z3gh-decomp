#include "common.h"

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);
s32 func_00188E28(void *);
void func_00188E50(s32, void *, s32 *);
void func_001A3E30(void *, s32);

extern s32 D_0041E210;
extern s32 D_0041E240;

void func_00189F78(void *arg0, s32 *arg1)
{
    s32 stack[36];
    s32 temp_s0;

    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041E210);
        return;
    }
    if (*arg1 == 0) {
        func_0018B740((s32)&D_0041E240);
        return;
    }
    temp_s0 = func_00188E28(arg0);
    func_00188E50(arg0, arg1, stack);
    func_001A3E30(temp_s0, stack);
}
