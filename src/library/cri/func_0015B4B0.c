#include "common.h"

typedef struct Object {
    u8 pad_00[0x98];
    s32 unknown_98;
} Object;

s32 func_0015B4B0(Object *arg0) { return arg0->unknown_98; }
