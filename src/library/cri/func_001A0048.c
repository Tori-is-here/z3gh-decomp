#include "common.h"

typedef struct Object {
    u8 pad_00[0xF60];
    s32 unknown_F60;
} Object;

s32 func_001A0048(Object *arg0) { return arg0->unknown_F60; }
