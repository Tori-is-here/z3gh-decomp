#include "common.h"

typedef struct Object {
    u8 pad_00[0x9A];
    s16 unknown_9A;
} Object;

void func_00151FA0(Object *arg0) { arg0->unknown_9A = 0; }
