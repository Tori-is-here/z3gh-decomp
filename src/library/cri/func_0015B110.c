#include "common.h"

typedef struct Object {
    u8 pad_00[0x9C];
    s32 unknown_9C;
} Object;

void func_0015B110(Object *arg0, s32 arg1) { arg0->unknown_9C = arg1; }
