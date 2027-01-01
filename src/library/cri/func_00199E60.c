#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
    u8 pad_18[0x28];
    s32 unknown_40;
} Object;

s32 WaitSema(s32);
s32 SignalSema(s32);

void func_00199E60(Object *arg0)
{
    WaitSema(arg0->unknown_40);
    arg0->unknown_14 = (arg0->unknown_14 + 4 + 0x7FF) / 0x800 * 0x800;
    SignalSema(arg0->unknown_40);
}
