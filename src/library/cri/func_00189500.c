#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
} Object;

void func_001A4690(s32);

void func_00189500(Object *arg0) { func_001A4690(arg0->unknown_AC); }
