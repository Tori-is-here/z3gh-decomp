#include "common.h"

void func_00180080(s32 *);
extern s32 D_003DCC88;

s32 func_00180030(s32 arg0, s32 arg1)
{
    if (arg0 == 0) {
        func_00180080(&D_003DCC88);
    } else {
        func_00180080(arg0 + 0x250);
    }
    return arg1;
}
