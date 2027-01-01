#include "common.h"

typedef struct Object {
    u8 pad_00[0x188];
    s32 unknown_188;
} Object;

s32 func_00185330(Object *arg0) { return arg0->unknown_188 != 0; }
