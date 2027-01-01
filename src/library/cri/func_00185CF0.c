#include "common.h"

typedef struct Object {
    u8 pad_00[0xBC];
    s32 unknown_BC;
} Object;

s32 func_00185CF0(Object *arg0) { return arg0->unknown_BC; }
