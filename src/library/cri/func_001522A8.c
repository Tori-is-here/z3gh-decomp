#include "common.h"

typedef struct Object {
    u8 pad_00[0x24];
    s16 unknown_24;
} Object;

s16 func_001522A8(Object *arg0) { return arg0->unknown_24; }
