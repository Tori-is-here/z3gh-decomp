#include "common.h"

typedef union Word {
    f32 value;
    s32 word;
} Word;

f32 func_0011F068(f32 arg0)
{
    s32 word;
    s32 exponent;
    u32 mask;
    u32 size;

    do {
        Word value;
        value.value = arg0;
        word = value.word;
    } while (0);
    size = word & 0x7FFFFFFF;
    exponent = (size >> 23) - 127;
    if (exponent < 23) {
        if (exponent < 0) {
            if (1.0e30f + arg0 > 0.0f) {
                if (word < 0) {
                    word = 0x80000000;
                } else if (size > 0x7FFFFF) {
                    word = 0x3F800000;
                }
            }
        } else {
            mask = 0x007FFFFF >> exponent;
            if ((word & mask) == 0)
                return arg0;
            if (1.0e30f + arg0 > 0.0f) {
                if (word > 0)
                    word += 0x00800000 >> exponent;
                word &= ~mask;
            }
        }
    } else {
        return arg0;
    }
    do {
        Word value;
        value.word = word;
        arg0 = value.value;
    } while (0);
    return arg0;
}
