#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    void *unknown_1C70;
} Object;

s32 func_00199EC0(Object *arg0) { return (*(s32 *)((u8 *)arg0->unknown_1C70 + 0xFC8)) != 0; }
