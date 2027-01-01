#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

void func_0016B370(s32);

void func_0018A9D0(Object *arg0) { func_0016B370(arg0->unknown_4C); }
