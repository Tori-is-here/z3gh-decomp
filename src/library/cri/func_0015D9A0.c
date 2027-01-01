#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
} Object;

void func_0015D9A0(Object *arg0, s32 arg1) { arg0->unknown_0C = arg1; }
