#include "common.h"

s32 func_00188190();
s32 func_00188E28(s32);
void func_0018B740(s32 *);
void func_001A4830(s32, s32);
extern s32 D_0041E2D0;

void func_0018A268(s32 arg0, s32 arg1)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041E2D0);
        return;
    }
    func_001A4830(func_00188E28(arg0), arg1);
}
