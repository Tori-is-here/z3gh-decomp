#include "common.h"

typedef struct Object {
    u8 pad_00[0x2B0];
    s32 unknown_2B0;
} Object;

void func_00187648(Object *arg0, s32 arg1) { arg0->unknown_2B0 = arg1; }
