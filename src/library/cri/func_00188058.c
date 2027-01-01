#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_0019E1D0(s32);

void func_00188058(Object *arg0) { func_0019E1D0(arg0->unknown_40); }
