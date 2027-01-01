#include "common.h"

typedef struct Object {
    u8 pad_00[0x94];
    s32 unknown_94;
} Object;

s32 func_00152668(Object *arg0) { return arg0->unknown_94; }
