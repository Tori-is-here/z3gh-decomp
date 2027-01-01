#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
} Object;

s32 func_0019B5A0(Object *arg0) { return arg0->unknown_48; }
