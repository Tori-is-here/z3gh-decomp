#include "common.h"

s32 func_00187CA8(s32);
s32 func_00188190();
void func_0018B740(s32 *);
s32 func_001942D0(s32);
extern s32 D_0041D178;

s32 func_001855C0(s32 arg0)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041D178);
        return 0;
    }
    return func_001942D0(func_00187CA8(arg0));
}
