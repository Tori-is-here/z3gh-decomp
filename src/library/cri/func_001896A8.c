#include "common.h"

s32 func_00188190();
s32 func_00188E28(s32);
void func_0018B740(s32 *);
void func_001A4598(s32, s32);
extern s32 D_0041E0A8;

void func_001896A8(s32 arg0, s32 arg1)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041E0A8);
        return;
    }
    func_001A4598(func_00188E28(arg0), arg1);
}
