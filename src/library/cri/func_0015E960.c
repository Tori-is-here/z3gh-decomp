#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s8 unknown_44;
} Object;

void func_0015E960(Object *arg0, s8 arg1) { arg0->unknown_44 = arg1; }
