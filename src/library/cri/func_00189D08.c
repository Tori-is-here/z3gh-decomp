#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
} Object;

void func_001A45B8(s32);

void func_00189D08(Object *arg0) { func_001A45B8(arg0->unknown_AC); }
