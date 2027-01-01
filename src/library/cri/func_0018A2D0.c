#include "common.h"

s32 func_00188190();
s32 func_00188E28(s32);
void func_0018B740(s32 *);
s32 func_001A4888(s32);
extern s32 D_0041E300;

s32 func_0018A2D0(s32 arg0)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041E300);
        return 0;
    }
    return func_001A4888(func_00188E28(arg0));
}
