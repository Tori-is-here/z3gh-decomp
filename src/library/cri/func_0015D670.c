#include "common.h"

typedef struct Object {
    u8 pad_00[0x58];
    s32 unknown_58;
} Object;

void func_0015D670(Object *arg0, s32 arg1) { arg0->unknown_58 = arg1; }
