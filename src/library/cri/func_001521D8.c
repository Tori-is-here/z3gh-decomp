#include "common.h"

typedef struct Object {
    u8 pad_00[0x98];
    s16 unknown_98;
} Object;

s16 func_001521D8(Object *arg0) { return arg0->unknown_98; }
