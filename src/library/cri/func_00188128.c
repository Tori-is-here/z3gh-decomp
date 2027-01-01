#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
} Object;

void func_0018C6D8(s32);

void func_00188128(Object *arg0) { func_0018C6D8(arg0->unknown_44); }
