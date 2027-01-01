#include "common.h"

void func_00176C98(s32 *);
extern s32 D_003DCC20;

s32 func_00176C48(s32 arg0, s32 arg1)
{
    if (arg0 == 0) {
        func_00176C98(&D_003DCC20);
    } else {
        func_00176C98(arg0 + 4);
    }
    return arg1;
}
