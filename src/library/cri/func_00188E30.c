#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
} Object;

void func_00188E30(Object *arg0, s32 arg1) { arg0->unknown_AC = arg1; }
