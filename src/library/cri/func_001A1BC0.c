#include "common.h"

typedef struct Object {
    u8 pad_00[0x1D88];
    s32 unknown_1D88;
} Object;

s32 func_0018FDA8(u8 *, s32, s32);

void func_001A1BC0(Object *arg0, s32 arg1) { func_0018FDA8(arg0, arg0->unknown_1D88, arg1); }
