#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
} Object;

void func_0015D668(Object *arg0, s32 arg1) { arg0->unknown_48 = arg1; }
