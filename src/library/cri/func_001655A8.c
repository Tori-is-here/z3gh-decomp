#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
} Object;

s8 func_001655A8(Object *arg0) { return arg0->unknown_02; }
