#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
} Object;

void func_001A4460(s32);

void func_001891F0(Object *arg0) { func_001A4460(arg0->unknown_AC); }
