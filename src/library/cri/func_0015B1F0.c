#include "common.h"

typedef struct Object {
    u8 pad_00[0x3C];
    s32 unknown_3C;
} Object;

s32 func_0015B1F0(Object *arg0) { return arg0->unknown_3C; }
