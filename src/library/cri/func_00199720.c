#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
    u8 pad_18[0x28];
    s32 unknown_40;
    u8 pad_44[0x4];
    s64 unknown_48;
} Object;

s32 WaitSema(s32);
s32 SignalSema(s32);

void func_00199720(Object *arg0, s32 arg1)
{
    WaitSema(arg0->unknown_40);
    arg0->unknown_14 = (s32)(arg0->unknown_14 + arg1);
    arg0->unknown_48 = (s64)(arg1 + arg0->unknown_48);
    SignalSema(arg0->unknown_40);
}
