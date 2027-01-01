#include "common.h"

typedef struct Object {
    u8 pad_00[0x2A8];
    s32 unknown_2A8;
    s32 unknown_2AC;
    u8 pad_2B0[0xC];
    s32 unknown_2BC;
} Object;

s32 func_001828E0(Object *);
s32 func_00180030(void *, u32);

s32 func_00180448(Object *arg0, s32 *arg1, s32 *arg2, s32 *arg3)
{
    if (func_001828E0(arg0) != 0)
        return func_00180030(NULL, 0xFF03020F);
    *arg1 = arg0->unknown_2AC << 11;
    *arg2 = arg0->unknown_2BC;
    if (arg0->unknown_2A8 == 0x3FFFF)
        *arg3 = -1;
    else
        *arg3 = arg0->unknown_2BC * arg0->unknown_2A8 / 1800;
    return 0;
}
