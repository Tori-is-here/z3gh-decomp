#include "common.h"

typedef struct Object {
    u8 pad_00[0x1DC];
    s32 unknown_1DC;
} Object;

s32 func_001880E0(Object *arg0) { return arg0->unknown_1DC; }
