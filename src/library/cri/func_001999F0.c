#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C];
    u32 unknown_1C;
    u32 unknown_20;
    u32 unknown_24;
    u32 unknown_28;
    u32 unknown_2C;
    u32 unknown_30;
    u32 unknown_34;
    u32 unknown_38;
    u32 unknown_3C;
    s32 unknown_40;
    s32 unknown_44;
} Object;

s32 WaitSema(s32);
void setD4_CHCR(u32);
void setD3_CHCR(u32);
s32 SignalSema(s32);

s32 func_001999F0(Object *arg0)
{
    WaitSema(arg0->unknown_40);
    arg0->unknown_44 = 0;
    setD4_CHCR(5);
    arg0->unknown_1C = *(volatile u32 *)0x1000B410;
    arg0->unknown_20 = *(volatile u32 *)0x1000B430;
    arg0->unknown_24 = *(volatile u32 *)0x1000B420;
    arg0->unknown_28 = *(volatile u32 *)0x1000B400;
    while (*(volatile u32 *)0x10002010 & 0xF0) {
    }
    setD3_CHCR(0);
    arg0->unknown_2C = *(volatile u32 *)0x1000B010;
    arg0->unknown_30 = *(volatile u32 *)0x1000B020;
    arg0->unknown_34 = *(volatile u32 *)0x1000B000;
    arg0->unknown_38 = *(volatile u32 *)0x10002020;
    arg0->unknown_3C = *(volatile u32 *)0x10002010;
    SignalSema(arg0->unknown_40);
    return 1;
}
