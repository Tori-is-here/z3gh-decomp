#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    f32 scale;
} Object;

s32 func_001A5558(Object *);

void func_001A5320(Object *arg0, u32 *arg1, u32 *arg2)
{
    s32 i;
    f32 scale = arg0->scale;

    if (func_001A5558(arg0) == 1) {
        for (i = 0; i < 256; i++)
            arg2[i] = (arg1[i] & 0x7FFFFF80) << 1;
        return;
    }
    for (i = 0; i < 256; i++) {
        if (arg1[i] == 0)
            arg1[i] = 1;
        arg2[i] = (u32)(16777215.0f / (scale * (f32)arg1[i] / 2147483520.0f));
    }
}
