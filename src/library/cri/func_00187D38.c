#include "common.h"

s32 func_001856E8(s32);
s32 func_00187DA0(s32);
s32 func_00188190();
void func_0018B740(s32 *);
extern s32 D_0041D820;

s32 func_00187D38(s32 arg0)
{
    s32 temp_s0;

    if (func_00188190() == 0) {
        func_0018B740(&D_0041D820);
        return 0;
    }
    temp_s0 = func_00187DA0(arg0);
    return temp_s0 + func_001856E8(arg0);
}
