#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
    s32 unknown_18;
} Object;

s32 func_0016B640();

extern s32 D_0041B3C8;
extern s32 D_0041B460;

void func_0016B4A0(Object *arg0, s32 arg1)
{
    if (arg0 == 0) {
        func_0016B640((s32)&D_0041B3C8, arg1);
        return;
    }
    if ((arg1 < 0) || (arg0->unknown_18 < arg1)) {
        func_0016B640((s32)&D_0041B460);
        return;
    }
    arg0->unknown_14 = arg1;
}
