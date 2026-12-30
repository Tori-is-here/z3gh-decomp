#include "m2c_prelude.h"

extern s16 D_0057E7F4[];

void func_002F90E0(u8 *arg0)
{
    s32 temp_a2;
    temp_a2 = *((s32 *)(arg0 + 0x248)) + (*((s16 *)(arg0 + 0x10)) << 5);
    *((s32 *)(arg0 + 0x20)) = 0;
    *((s32 *)(arg0 + 0x24)) = 0;
    *((s32 *)(arg0 + 0x28)) = *((s32 *)(temp_a2 + 0xe0));
    *((u16 *)(arg0 + 0x2c)) = *((u16 *)(temp_a2 + 0xc8));
    *((s16 *)(arg0 + 0x2e)) = 0;
    *(arg0 + 0x30) = *((u8 *)(temp_a2 + 0xca));
    *(arg0 + 0x31) = *((u8 *)(temp_a2 + 0xcb));
    *(arg0 + 0x32) = *((u8 *)(temp_a2 + 0xcc));
    *(arg0 + 0x33) = *((u8 *)(temp_a2 + 0xcd));
    *(arg0 + 0x34) = *((u8 *)(temp_a2 + 0xce));
    *(arg0 + 0x35) = *((u8 *)(temp_a2 + 0xcf));
    *(arg0 + 0x36) = *((u8 *)(temp_a2 + 0xd0));
    *(arg0 + 0x37) = *((u8 *)(temp_a2 + 0xd1));
    *((u16 *)(arg0 + 0x38)) = *((u16 *)(temp_a2 + 0xd2));
    *((u16 *)(arg0 + 0x3a)) = *((u16 *)(temp_a2 + 0xd4));
    *((u16 *)(arg0 + 0x3c)) = *((u16 *)(temp_a2 + 0xd6));
    *((u16 *)(arg0 + 0x3e)) = *((u16 *)(temp_a2 + 0xd8));
    *((u16 *)(arg0 + 0x40)) = *((u16 *)(temp_a2 + 0xda));
    *((u16 *)(arg0 + 0x42)) = *((u16 *)(temp_a2 + 0xdc));
    *((u16 *)(arg0 + 0x44)) = *((u16 *)(temp_a2 + 0xde));
    *((s16 *)(arg0 + 0x46)) = -1;
    *((s16 *)(arg0 + 0x48)) = -1;
    *((s16 *)(arg0 + 0x4a)) = -1;
    *((s16 *)(arg0 + 0x4c)) = -1;
    *((s16 *)(arg0 + 0x4e)) = -1;
    *((s16 *)(arg0 + 0x50)) = -1;
    *((s16 *)(arg0 + 0x52)) = -1;
    *((s16 *)(arg0 + 0x54)) = -1;
    *D_0057E7F4 = *((s16 *)(arg0 + 0x10));
}
