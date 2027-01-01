#include "common.h"

void memset(s32, s32, s32);

void func_001A0990(void *arg0)
{
    memset(arg0 + 0x18, 0, 0xF0);
    (*(s32 *)((u8 *)arg0 + 0x14)) = 0;
    (*(s32 *)((u8 *)arg0 + 0x19C)) = (s32)((*(s32 *)((u8 *)arg0 + 0x19C)) + 1);
}
