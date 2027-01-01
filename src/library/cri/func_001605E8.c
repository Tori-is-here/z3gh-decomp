#include "common.h"

s32 func_001541D0(s32, s32, s32, s32, s32, s32);

extern s32 D_00436980;

s32 *func_001605E8(s32 arg0)
{
    s32 stack[8];

    func_001541D0(arg0, 0x800, &stack[5], (s32)&D_00436980, &stack[4], stack);
    return (stack[5] != 0) ? &D_00436980 : 0;
}
