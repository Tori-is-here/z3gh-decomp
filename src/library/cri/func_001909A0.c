#include "common.h"

s32 func_0017EF90(void);
s32 func_0017CE98(s32, s32, s32, s32, s32);
s32 func_0017F120(s32 *);

s32 func_001909A0(s32 arg0, s32 arg1)
{
    s32 stack[4];
    s32 temp_v0;

    temp_v0 = func_0017EF90();
    if (temp_v0 == 0) {
        return arg0 + ((arg1 < 7) ? arg1 : 6);
    }
    func_0017CE98(temp_v0, arg0, arg1, stack, &stack[1]);
    func_0017F120(temp_v0);
    return arg0 + stack[0];
}
