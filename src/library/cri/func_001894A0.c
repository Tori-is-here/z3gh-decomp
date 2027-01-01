#include "common.h"

s32 func_00188190();
s32 func_00188E28(s32);
void func_0018B740(s32 *);
s32 func_001A4428(s32);
extern s32 D_0041DFF8;

s32 func_001894A0(s32 arg0)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041DFF8);
        return 0;
    }
    return func_001A4428(func_00188E28(arg0));
}
