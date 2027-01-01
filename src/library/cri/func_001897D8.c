#include "common.h"

s32 func_00188190();
s32 func_00188E28(s32);
void func_0018B740(s32 *);
s32 func_001A45B0(s32);
extern s32 D_0041E150;

s32 func_001897D8(s32 arg0)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041E150);
        return 0;
    }
    return func_001A45B0(func_00188E28(arg0));
}
