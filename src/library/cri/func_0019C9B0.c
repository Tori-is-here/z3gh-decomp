#include "common.h"

typedef struct Object {
    u8 pad_00[0x1BF4];
    s32 unknown_1BF4;
} Object;

s32 func_0018FE78(s32, s32);

s32 func_0019C9B0(Object *arg0) { return func_0018FE78((s32)arg0, arg0->unknown_1BF4) != 0; }
