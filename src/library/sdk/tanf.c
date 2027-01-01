#include "common.h"

typedef union Value {
    f32 value;
    s32 word;
} Value;

f32 func_0011E220(f32, f32, s32);
s32 func_0011D2E0(f32, f32 *);

f32 tanf(f32 arg0)
{
    f32 parts[2];
    f32 zero = 0.0f;
    s32 count;
    s32 word;
    s32 size;

    do {
        Value value;
        value.value = arg0;
        word = value.word;
    } while (0);
    size = word & 0x7FFFFFFF;
    if (size <= 0x3F490FDA)
        return func_0011E220(arg0, zero, 1);
    else {
        count = func_0011D2E0(arg0, parts);
        return func_0011E220(parts[0], parts[1], 1 - ((count & 1) << 1));
    }
}
