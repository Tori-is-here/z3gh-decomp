#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
} Object;

void func_001A46B0(s32);

void func_0018A208(Object *arg0) { func_001A46B0(arg0->unknown_AC); }
