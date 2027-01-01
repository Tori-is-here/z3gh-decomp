#include "common.h"

typedef struct Object {
    u8 pad_00[0x3];
    s8 unknown_03;
} Object;

s32 func_0016B640(s32, ...);

extern s32 D_0041B3C8;

void func_0016B5B0(Object *arg0, s32 arg1)
{
    if (arg0 == 0) {
        func_0016B640((s32)&D_0041B3C8);
        return;
    }
    arg0->unknown_03 = arg1;
}
