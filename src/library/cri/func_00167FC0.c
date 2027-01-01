#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_03[0x11];
    s32 unknown_14;
} Object;

void func_001675D0(s32, s32);

extern s32 D_0041AC08;

s32 func_00167FC0(Object *arg0)
{
    if (arg0 == 0) {
        func_001675D0(arg0, (s32)&D_0041AC08);
        return 0;
    }
    if (arg0->unknown_02 == 1) {
        return arg0->unknown_14 << 0xB;
    }
    return 0;
    return arg0->unknown_14 << 0xB;
}
