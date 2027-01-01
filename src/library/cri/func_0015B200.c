#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

s32 func_0015B200(Object *arg0) { return arg0->unknown_40; }
