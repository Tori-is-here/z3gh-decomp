#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    s32 unknown_AC;
} Object;

void func_001A4950(s32);

void func_0018A130(Object *arg0) { func_001A4950(arg0->unknown_AC); }
