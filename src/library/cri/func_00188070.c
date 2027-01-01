#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_0019E0F8(s32);

void func_00188070(Object *arg0) { func_0019E0F8(arg0->unknown_40); }
