#include "common.h"

s32 func_00182F98();
s32 func_00183050(s32);
void func_0018B740(s32 *);
extern s32 D_0041CB18;

s32 func_001830A8(s32 arg0)
{
    s32 temp_s0;

    if (arg0 == 0) {
        func_0018B740(&D_0041CB18);
        return 0;
    }
    temp_s0 = func_00182F98();
    return temp_s0 + func_00183050(arg0);
}
