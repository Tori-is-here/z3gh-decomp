#include "common.h"

typedef struct Object {
    u8 pad_00[0x3B0];
    s32 unknown_3B0;
} Object;

void func_001768C8(s32);

void func_00182980(Object *arg0) { func_001768C8(arg0->unknown_3B0); }
