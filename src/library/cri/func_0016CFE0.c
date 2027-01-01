#include "common.h"

typedef struct Object {
    u8 pad_00[0xE8];
    s32 unknown_E8;
} Object;

void func_0016C760(s32);

void func_0016CFE0(Object *arg0) { func_0016C760(arg0->unknown_E8); }
