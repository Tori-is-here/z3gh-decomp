#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    u8 pad_02[0x1A];
    s32 unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
} Object;

s32 func_0016B640(s32, ...);

extern s32 D_0041B3C8;

void func_0016B018(Object *arg0)
{
    if (arg0 == 0) {
        func_0016B640((s32)&D_0041B3C8);
        return;
    }
    if (arg0->unknown_01 == 0) {
        arg0->unknown_1C = 0;
        arg0->unknown_20 = 0;
        arg0->unknown_24 = 0;
    }
}
