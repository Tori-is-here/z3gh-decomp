#include "common.h"

typedef struct Object {
    u8 pad_00[0x90];
    s32 unknown_90;
} Object;

s32 func_00152670(Object *arg0) { return arg0->unknown_90; }
