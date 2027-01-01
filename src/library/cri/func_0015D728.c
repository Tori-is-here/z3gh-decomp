#include "common.h"

typedef struct Object {
    u8 pad_00[0x78];
    s32 unknown_78;
} Object;

void func_0015D728(Object *arg0, s32 arg1) { arg0->unknown_78 = arg1; }
