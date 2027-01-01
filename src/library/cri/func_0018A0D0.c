#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
} Object;

void func_001A4930(s32);

void func_0018A0D0(Object *arg0) { func_001A4930(arg0->unknown_AC); }
