#include "common.h"

typedef struct Object {
    u8 pad_00[0x78];
    s32 unknown_78;
    s16 unknown_7C;
    u8 pad_7E[0x2];
    f64 unknown_80;
} Object;

extern s32 D_003C4880;

static __inline__ s32 is_too_small(s32 value, s32 limit) { return limit <= 0 ? value : 0; }

void func_0015BF58(Object *arg0)
{
    s32 blocks = (arg0->unknown_78 - 1) / 7;
    s32 limit = D_003C4880;

    if (blocks + 1 < limit)
        limit = blocks + 1;
    if (is_too_small(1, limit))
        limit = 1;
    arg0->unknown_7C = limit;
    if (!arg0->unknown_78)
        arg0->unknown_80 = 32767.0;
    else
        arg0->unknown_80 = 32767.0 / arg0->unknown_78;
}
