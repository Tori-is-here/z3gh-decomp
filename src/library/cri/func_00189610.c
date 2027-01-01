#include "common.h"

s32 func_00188190();
s32 func_00188E28(s32);
void func_0018B740(s32 *);
void func_001A4430(s32, s32, s32);
void func_001A4458(s32, s32);
extern s32 D_0041E070;

void func_00189610(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 temp_v0;

    if (func_00188190() == 0) {
        func_0018B740(&D_0041E070);
        return;
    }
    temp_v0 = func_00188E28(arg0);
    func_001A4430(temp_v0, arg1, arg2);
    func_001A4458(temp_v0, arg3);
}
