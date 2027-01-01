#include "common.h"

typedef struct Object {
    u8 pad_00[0x2AC];
    s32 unknown_2AC;
} Object;

void func_00187640(Object *arg0, s32 arg1) { arg0->unknown_2AC = arg1; }
