#include "common.h"

typedef struct Object {
    u8 pad_00[0x6C];
    s32 unknown_6C;
} Object;

void func_0015D708(Object *arg0, s32 arg1) { arg0->unknown_6C = arg1; }
