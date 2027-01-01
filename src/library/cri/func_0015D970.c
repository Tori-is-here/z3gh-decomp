#include "common.h"

typedef struct Object {
    u8 pad_00[0x30];
    s32 unknown_30;
} Object;

void func_0015D970(Object *arg0, s32 arg1) { arg0->unknown_30 = arg1; }
