#include "common.h"

s32 func_00158B70(void);
s32 func_0018BEB8(s32);
s32 func_0018C0D0(s32);
void func_0018BED8(s32);

s32 func_0018BDD0(s32 arg0)
{
    s32 result = 0;
    s32 state = func_00158B70();

    if (state == 1) {
        if (func_0018BEB8(arg0) == 1)
            result = func_0018C0D0(arg0);
    } else {
        func_0018BED8(arg0);
        result = func_0018C0D0(arg0);
    }
    return result;
}
