#include "common.h"

void *memset(void *, s32, u32);

extern s32 D_003DEB50;

void func_001A3700(void)
{
    memset(&D_003DEB50, 0, 0xC8);
    (*(s32 *)((u8 *)&D_003DEB50 + 4)) = 8;
}
