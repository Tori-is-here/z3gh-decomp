#include "common.h"

typedef struct Object {
    u8 pad_00[0x1AC];
    s32 unknown_1AC;
} Object;

s32 func_00187660(Object *arg0) { return arg0->unknown_1AC != 0; }
