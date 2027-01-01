#include "common.h"

typedef struct Object {
    u8 pad_00[0x58];
    s32 unknown_58;
} Object;

s32 func_00184C08(Object *arg0) { return arg0->unknown_58; }
