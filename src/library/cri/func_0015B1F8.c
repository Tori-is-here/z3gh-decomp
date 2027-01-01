#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_0015B1F8(Object *arg0, s32 arg1) { arg0->unknown_40 = arg1; }
