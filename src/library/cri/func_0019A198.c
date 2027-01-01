#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    void *unknown_1C70;
} Object;

s32 func_0019A198(Object *arg0) { return (*(s32 *)((u8 *)arg0->unknown_1C70 + 0x109C)); }
