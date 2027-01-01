#include "common.h"

typedef struct Object {
    u8 pad_00[0x210];
    s32 unknown_210;
} Object;

s32 func_00184B58(Object *arg0) { return arg0->unknown_210; }
