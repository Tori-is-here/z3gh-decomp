#include "common.h"

typedef struct Object {
    u8 pad_00[0x3B0];
    s32 unknown_3B0;
} Object;

void func_00176918(s32);

void func_00182998(Object *arg0) { func_00176918(arg0->unknown_3B0); }
