#include "common.h"

typedef struct Pair {
    char text[2];
} Pair;

typedef struct Object {
    u8 pad_00[0x10];
    Pair unknown_10;
} Object;

s32 func_00122138(Pair *);

s32 func_001A5BE8(Object *arg0, s32 arg1)
{
    Pair pair;

    if (arg0 == NULL || arg1 < 0)
        return 0;
    pair = arg0->unknown_10;
    return func_00122138(&pair);
}
