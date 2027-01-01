#include "common.h"

typedef struct Object {
    u8 pad_00[0xCC];
    s32 unknown_CC;
} Object;

s32 func_001522E0(Object *arg0) { return arg0->unknown_CC; }
