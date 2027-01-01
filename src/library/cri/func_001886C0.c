#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_001940A8(s32, s32, s32);

void func_001886C0(Object *arg0, s32 arg1) { func_001940A8(arg0->unknown_40, 5, arg1); }
