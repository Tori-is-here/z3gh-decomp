#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
} Object;

void func_001A4A10(s32);

void func_0018A1C0(Object *arg0) { func_001A4A10(arg0->unknown_AC); }
