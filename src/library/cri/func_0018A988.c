#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

void func_0016B1E8(s32);

void func_0018A988(Object *arg0) { func_0016B1E8(arg0->unknown_4C); }
