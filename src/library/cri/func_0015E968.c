#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s8 unknown_44;
} Object;

s8 func_0015E968(Object *arg0) { return arg0->unknown_44; }
