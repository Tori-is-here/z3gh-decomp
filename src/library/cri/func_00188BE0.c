#include "common.h"

s32 func_00187CA8(s32);
s32 func_00188190();
void func_0018B740(s32 *);
void func_0019AC60(s32, s32);
extern s32 D_0041DD40;

void func_00188BE0(s32 arg0, s32 arg1)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041DD40);
        return;
    }
    func_0019AC60(func_00187CA8(arg0), arg1);
}
