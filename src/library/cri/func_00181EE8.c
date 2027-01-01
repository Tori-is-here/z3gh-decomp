#include "common.h"

typedef struct Stats {
    u8 pad_00[0xC];
    s32 unknown_0C;
    s32 unknown_10;
} Stats;

typedef struct Object {
    u8 pad_000[0x194];
    s32 unknown_194;
    u8 pad_198[0xB8];
    Stats stats;
    u8 pad_264[0x11C];
    s32 unknown_380;
    s32 unknown_384;
} Object;

s32 func_00181D90(void *);
s32 func_00181FB8(void *, s32, s32);

s32 func_00181EE8(Object *arg0, s32 arg1, void *arg2)
{
    Stats *stats = &arg0->stats;
    s32 state = arg0->unknown_194;
    s32 result;
    s32 kind;

    if (arg0->unknown_380 != 0) {
        arg0->unknown_380 = 0;
        arg0->unknown_384++;
        stats->unknown_0C++;
        if (state == 0)
            return -2;
        stats->unknown_10++;
    }
    result = state == 0 ? -2 : -3;
    do {
        kind = func_00181D90(arg2);
        if (kind == 0)
            break;
        if (kind & arg1) {
            result = 0;
            break;
        }
    } while (func_00181FB8(arg2, 1, 4) == 4);
    return result;
}
