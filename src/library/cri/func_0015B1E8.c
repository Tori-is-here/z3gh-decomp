#include "common.h"

typedef struct Object {
    u8 pad_00[0x3C];
    s32 unknown_3C;
} Object;

void func_0015B1E8(Object *arg0, s32 arg1) { arg0->unknown_3C = arg1; }
