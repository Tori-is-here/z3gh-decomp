#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    u8 pad_10[0x4];
    s32 unknown_14;
} Object;

s32 func_00184858(Object *arg0)
{
    if (arg0->unknown_04 == 0)
        return 0;
    if (arg0->unknown_08 * arg0->unknown_0C > 0x65400)
        return 0;
    if (arg0->unknown_04 == 2)
        return 0;
    if (arg0->unknown_04 == 1) {
        switch (arg0->unknown_14) {
        case 0:
        case 6000:
        case 12000:
        case 24000:
        case 48000:
            break;
        default:
            return 0;
        }
    }
    return 1;
}
