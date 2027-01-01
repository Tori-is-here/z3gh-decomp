#include "common.h"

typedef struct Object {
    u8 pad_00[0x54];
    s32 unknown_54;
} Object;

void func_0015D678(Object *arg0, s32 arg1) { arg0->unknown_54 = arg1; }
