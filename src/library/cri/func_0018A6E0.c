#include "common.h"

s32 func_00188190();
void func_0018A5E0(s32, s32);
void func_0018A738(s32);
void func_0018B740(s32 *, s32);
extern s32 D_0041E4F8;

void func_0018A6E0(s32 arg0)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041E4F8, 0);
        return;
    }
    func_0018A5E0(arg0, 0);
    func_0018A738(arg0);
}
