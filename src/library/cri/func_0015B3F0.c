#include "common.h"

typedef struct Object {
    u8 unknown_00;
    u8 unknown_01;
    u8 pad_02[2];
    void *unknown_04;
} Object;

s32 func_001522E0(void *);
s16 func_001522F0(void *, s32);

s32 func_0015B3F0(Object *arg0, s32 arg1)
{
    if (func_001522E0(arg0->unknown_04) > 0) {
        s32 kind = arg0->unknown_01;
        if (kind == 2 || kind == 3)
            return func_001522F0(arg0->unknown_04, arg1);
    }
    return -0x80;
}
