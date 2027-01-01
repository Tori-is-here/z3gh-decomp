#include "common.h"

void func_0019F9E8(void *, s32 *, s32 *);
s32 func_00182BC8(s32, s32, s32);

void func_0018E168(void *arg0, s32 *arg1, s32 arg2)
{
    s32 scale;
    s32 rate;

    func_0019F9E8(arg0, &scale, &rate);
    *arg1 = func_00182BC8(arg2, scale, rate);
}
