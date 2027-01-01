#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_03[0x25];
    s32 unknown_28;
} Object;

void func_00169110(s32, s32);

extern s32 D_0041B110;

s32 func_00169D30(Object *arg0)
{
    if (arg0 == 0) {
        func_00169110(arg0, (s32)&D_0041B110);
        return 0;
    }
    if (arg0->unknown_02 == 1) {
        return arg0->unknown_28 << 0xB;
    }
    return 0;
    return arg0->unknown_28 << 0xB;
}
