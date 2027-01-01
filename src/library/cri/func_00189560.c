#include "common.h"

s32 func_00188190();
s32 func_00188E28(s32);
void func_0018B740(s32 *);
void func_001A4440(s32, s32, s32);
extern s32 D_0041E030;

void func_00189560(s32 arg0, s32 arg1, s32 arg2)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041E030);
        return;
    }
    func_001A4440(func_00188E28(arg0), arg1, arg2);
}
