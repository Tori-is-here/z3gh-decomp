#include "common.h"

typedef struct Object {
    u8 pad_00[0x49];
    s8 unknown_49;
} Object;

s8 func_0015E148(Object *arg0) { return arg0->unknown_49; }
