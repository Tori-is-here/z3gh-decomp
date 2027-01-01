#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

s32 func_0016B508(s32);

void func_0018AA58(Object *arg0, s32 *arg1) { *arg1 = func_0016B508(arg0->unknown_4C); }
