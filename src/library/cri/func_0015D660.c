#include "common.h"

typedef struct Object {
    u8 pad_00[0x5C];
    s32 unknown_5C;
} Object;

void func_0015D660(Object *arg0, s32 arg1) { arg0->unknown_5C = arg1; }
