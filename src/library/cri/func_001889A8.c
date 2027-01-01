#include "common.h"

s32 func_00187CA8(s32);
s32 func_00188190();
void func_0018B740(s32 *);
void func_0019DDF8(s32, s32, s32);
extern s32 D_0041DCA8;

void func_001889A8(s32 arg0, s32 arg1)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041DCA8);
        return;
    }
    func_0019DDF8(func_00187CA8(arg0), 7, arg1 != 1);
}
