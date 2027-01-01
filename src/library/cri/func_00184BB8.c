#include "common.h"

s32 func_00184C08(s32);
s32 func_00188190();
void func_0018B740(s32 *);
extern s32 D_0041D040;

s32 func_00184BB8(s32 arg0)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041D040);
        return 0;
    }
    return func_00184C08(arg0);
}
