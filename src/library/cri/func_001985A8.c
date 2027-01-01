#include "common.h"

typedef struct Pair {
    void *first;
    s32 second;
} Pair;

typedef struct Object {
    s32 unknown_00[7];
    Pair pairs[16];
} Object;

void func_001985A8(Object *arg0)
{
    s32 i;

    arg0->unknown_00[0] = 0;
    arg0->unknown_00[1] = 0;
    arg0->unknown_00[2] = 0;
    arg0->unknown_00[3] = 0;
    arg0->unknown_00[4] = 0;
    arg0->unknown_00[5] = 0;
    arg0->unknown_00[6] = 0;
    for (i = 0; i < 16; i++) {
        arg0->pairs[i].first = 0;
        arg0->pairs[i].second = 0;
    }
}
