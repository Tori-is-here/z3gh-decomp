#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
} Object;

s32 func_00189838(Object *arg0) { return arg0->unknown_0C == 2; }
