#include "common.h"

typedef struct Pair {
    s32 first;
    s32 second;
} Pair;

typedef struct Inner {
    u8 pad_00[0x1098];
    Pair unknown_1098;
} Inner;

typedef struct Object {
    u8 pad_00[0x1C70];
    Inner *unknown_1C70;
} Object;

extern s32 D_0044AA40;
extern Pair D_0044AA48;

s32 func_00191D58(Object *, u32);

s32 func_0019A1A8(s32 arg0, Pair *arg1, Object *arg2)
{
    D_0044AA40 = 1;
    D_0044AA48 = *arg1;

    arg2->unknown_1C70->unknown_1098 = *arg1;
    func_00191D58(arg2, 0xFF000F40);
    return 1;
}
