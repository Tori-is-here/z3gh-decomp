#include "common.h"

typedef struct Object {
    u8 pad_00[0x210];
    s32 unknown_210;
} Object;

void func_00184B38(Object *arg0) { arg0->unknown_210 = (s32)(arg0->unknown_210 + 1); }
