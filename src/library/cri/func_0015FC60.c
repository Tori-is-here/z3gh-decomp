#include "common.h"

extern s32 D_003C79A8;
extern s32 D_003C795C;

void func_0015FC60(s32 arg0)
{
    if (arg0 == 1)
        D_003C79A8 = 0x176A;
    else if (arg0 == 2)
        D_003C79A8 = 0x1388;
    D_003C795C = arg0;
}
