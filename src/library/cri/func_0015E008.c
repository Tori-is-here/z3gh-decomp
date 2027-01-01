#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    u8 pad_18[0x2D];
    s8 unknown_45;
    u8 pad_46[0xA];
    s32 unknown_50;
    s32 unknown_54;
} Object;

void func_001713C0();
s32 func_001713D8(void);

s32 func_0015E008(Object *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    func_001713C0(arg0);
    arg0->unknown_0C = arg3;
    arg0->unknown_10 = (arg4 << 0xB);
    arg0->unknown_14 = arg4;
    arg0->unknown_50 = arg1;
    arg0->unknown_54 = arg2;
    arg0->unknown_45 = 1;
    return func_001713D8();
}
