#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_0018E400(s32);

void func_00186F08(Object *arg0) { func_0018E400(arg0->unknown_40); }
