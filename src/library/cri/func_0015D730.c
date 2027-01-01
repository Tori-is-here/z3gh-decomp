#include "common.h"

typedef struct Object {
    u8 pad_00[0x7C];
    s32 unknown_7C;
} Object;

void func_0015D730(Object *arg0, s32 arg1) { arg0->unknown_7C = arg1; }
