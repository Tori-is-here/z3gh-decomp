#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    s32 unknown_1C70;
} Object;

void func_0017C9B8(s32, s32 *, s32);
extern s32 D_0044A9F8;

void func_0019A430(Object *arg0) { func_0017C9B8(arg0->unknown_1C70 + 0xFF0, &D_0044A9F8, 0x48); }
