#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
} Object;

s32 func_001881B8(Object *arg0) { return arg0->unknown_AC; }
