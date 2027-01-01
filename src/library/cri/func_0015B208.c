#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
} Object;

void func_0015B208(Object *arg0, s32 arg1) { arg0->unknown_44 = arg1; }
