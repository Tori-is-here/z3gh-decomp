#include "common.h"

s32 func_00188190();
s32 func_001881B0(s32);
void func_0018B740(s32 *);
extern s32 D_0041D7F0;

s32 func_00187CE8(s32 arg0)
{
    if (func_00188190() == 0) {
        func_0018B740(&D_0041D7F0);
        return 0;
    }
    return func_001881B0(arg0);
}
