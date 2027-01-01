#include "common.h"

typedef struct Object {
    u8 pad_00[0x3];
    s8 unknown_03;
} Object;

void func_0015D650(Object *arg0) { arg0->unknown_03 = 1; }
