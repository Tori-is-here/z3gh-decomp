#include "common.h"

typedef struct Object {
    u8 pad_00[0xD];
    s8 unknown_0D;
} Object;

s8 func_00152218(Object *arg0) { return arg0->unknown_0D; }
