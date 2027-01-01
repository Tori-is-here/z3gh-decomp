#include "common.h"

extern s32 D_00429624;
extern s32 D_0042962C;

void func_0010D420(s32 arg0)
{
    if (arg0 < 0) {
        *(s32 *)(((arg0 & 0x7FFFFFFF) * 0xC) + D_00429624) = 0;
        return;
    }
    *(s32 *)((arg0 * 0xC) + D_0042962C) = 0;
}
