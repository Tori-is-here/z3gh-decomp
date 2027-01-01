#include "common.h"

typedef struct Object {
    u8 pad_00[0x1D8];
    s32 unknown_1D8;
    s32 unknown_1DC;
    s32 unknown_1E0;
} Object;

void func_0016F5A0(s32, s32, s32);

void func_00183FB8(Object *arg0) { func_0016F5A0(arg0->unknown_1D8, arg0->unknown_1DC, arg0->unknown_1E0); }
