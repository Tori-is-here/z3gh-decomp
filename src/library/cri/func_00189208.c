#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
} Object;

void func_001A44B0(s32);

void func_00189208(Object *arg0) { func_001A44B0(arg0->unknown_AC); }
