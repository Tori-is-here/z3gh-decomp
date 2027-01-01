#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
} Object;

s32 func_00163EF0(s32);

void func_0015E970(Object *arg0, s32 *arg1) { *arg1 = func_00163EF0(arg0->unknown_08); }
