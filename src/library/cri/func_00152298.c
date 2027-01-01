#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C];
    s16 unknown_1C;
} Object;

s16 func_00152298(Object *arg0) { return arg0->unknown_1C; }
