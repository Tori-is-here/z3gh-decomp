#include "common.h"

typedef struct Object {
    u8 pad_00[0x30];
    s32 unknown_30;
} Object;

s32 func_0015D968(Object *arg0) { return arg0->unknown_30; }
