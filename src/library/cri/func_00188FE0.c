#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

typedef struct Object2 {
    u8 pad_00[0x30];
    s32 unknown_30;
} Object2;

void func_00188FE0(Object2 *arg0, Object *arg1) { arg1->unknown_4C = (s32)arg0->unknown_30; }
