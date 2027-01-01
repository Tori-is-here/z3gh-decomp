#include "common.h"

typedef struct Object {
    u8 pad_00[0xF];
    s8 unknown_0F;
} Object;

s8 func_00152288(Object *arg0) { return arg0->unknown_0F; }
