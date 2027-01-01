#include "common.h"

void memset(s32 *, s32, s32);
extern s32 D_003A30BC;
extern s32 D_0042C7E8;

s32 func_0010F380(void)
{
    D_003A30BC = 0;
    memset(&D_0042C7E8, 0, 4);
    return 0;
}
