#include "common.h"

typedef struct Object {
    u8 pad_00[0xF60];
    s32 unknown_F60;
} Object;

void func_001A0040(Object *arg0, s32 arg1) { arg0->unknown_F60 = arg1; }
