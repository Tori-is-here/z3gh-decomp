#include "common.h"

typedef struct Object {
    u8 pad_00[0xE0];
    s16 unknown_E0;
} Object;

s16 func_001522E8(Object *arg0) { return arg0->unknown_E0; }
