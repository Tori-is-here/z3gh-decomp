#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
} Object;

s32 func_001880D8(Object *arg0) { return arg0->unknown_44; }
