#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    u8 pad_10[0x4];
    s32 unknown_14;
} Object;

s32 func_0018EF50(Object *arg0)
{
    if (arg0->unknown_04 == 0)
        return -1;
    if (arg0->unknown_00 == 0) {
        if (arg0->unknown_08 == 0)
            return -1;
        if (arg0->unknown_0C <= 0)
            return -1;
        if (arg0->unknown_14 > 0)
            return -1;
    }
    return 0;
}
