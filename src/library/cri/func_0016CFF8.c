#include "common.h"

typedef struct Object {
    u8 pad_00[0xE8];
    s32 unknown_E8;
} Object;

void func_0016C7D0(s32, s16);

void func_0016CFF8(Object *arg0, s16 arg1) { func_0016C7D0(arg0->unknown_E8, arg1); }
