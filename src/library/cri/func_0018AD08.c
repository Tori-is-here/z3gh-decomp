#include "common.h"

typedef struct Object {
    u8 pad_00[0x2A8];
    s32 unknown_2A8;
} Object;

s32 func_0018AD08(Object *arg0) { return arg0->unknown_2A8; }
