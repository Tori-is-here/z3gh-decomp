#include "common.h"

s32 func_00188190();
s32 func_00188E28(s32);
void func_0018B740(s32 *);
void func_001A45A8(s32, s32);
extern s32 D_0041E118;

void func_00189770(s32 arg0, s32 arg1)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041E118);
        return;
    }
    func_001A45A8(func_00188E28(arg0), arg1);
}
