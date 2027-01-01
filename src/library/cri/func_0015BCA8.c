#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s16 unknown_04;
    s16 unknown_06;
    s16 unknown_08;
    s16 unknown_0A;
} Object;

s16 func_0015BCA8(Object *arg0, s16 arg1)
{
    s32 value;
    s16 result;

    if (arg0 != NULL) {
        value = ((arg0->unknown_04 * arg0->unknown_08 + arg0->unknown_06 * arg0->unknown_0A) >> 12) + arg1;
        if (value < 0x7FFF)
            result = value < -0x8000 ? -0x8000 : value;
        else
            result = 0x7FFF;
        arg0->unknown_0A = arg0->unknown_08;
        arg0->unknown_08 = result;
        return result;
    }
    return arg1;
}
