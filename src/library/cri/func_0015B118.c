#include "common.h"

typedef struct Object {
    u8 pad_00[0x9C];
    s32 unknown_9C;
} Object;

s32 func_0015B118(Object *arg0) { return arg0->unknown_9C; }
