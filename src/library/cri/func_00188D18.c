#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_00192138(s32);

void func_00188D18(Object *arg0) { func_00192138(arg0->unknown_40); }
