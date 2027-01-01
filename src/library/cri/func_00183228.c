#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
    s32 unknown_0C;
} Object;

typedef struct Pair {
    s32 first;
    s32 second;
} Pair;

extern s32 D_003DD218;
extern s32 D_003DD21C;
extern s32 D_003DD220[2];

s32 func_00184938(s32, s32);

s32 func_00183228(s32 arg0, Object *arg1, Pair *arg2)
{
    s32 sizes[2];
    s32 result = 0;

    sizes[0] = arg1->unknown_08 * arg1->unknown_0C * 9 / 2 + 0x2840;
    sizes[1] = 0x840D0;
    if (D_003DD218 != 0) {
        if (D_003DD218 < 2 || D_003DD21C < sizes[0] || D_003DD21C < sizes[1]) {
            arg2->first = 0;
            arg2->second = 0;
            result = -1;
        } else {
            {
                s32 first = D_003DD220[0];
                arg2->second = D_003DD220[1];
                arg2->first = first;
            }
        }
    } else {
        arg2->first = func_00184938(arg0, sizes[0]);
        arg2->second = func_00184938(arg0, sizes[1]);
    }
    if (arg2->first == 0 || arg2->second == 0)
        result = -1;
    return result;
}
