#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

s32 func_001881A8(Object *arg0) { return arg0->unknown_4C; }
