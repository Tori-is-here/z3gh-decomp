#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
} Object;

void func_0018C590(s32);

void func_00188140(Object *arg0) { func_0018C590(arg0->unknown_44); }
