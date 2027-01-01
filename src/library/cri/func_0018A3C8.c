#include "common.h"

s32 func_00188190();
s32 func_00188E28(s32);
void func_0018B740(s32 *);
void func_001A46C0(s32, s32);
extern s32 D_0041E330;

void func_0018A3C8(s32 arg0, s32 arg1)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041E330);
        return;
    }
    func_001A46C0(func_00188E28(arg0), arg1);
}
