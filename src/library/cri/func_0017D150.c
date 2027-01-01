#include "bit_reader.h"

typedef struct Clock {
    s32 is_first;
    u32 time;
    u32 rate;
} Clock;

void func_0017D150(Clock *arg0, u8 *arg1, s32 *arg2)
{
    u8 *data;
    u32 window;
    u32 word;
    s32 bit;
    u32 kind;
    u32 high;
    u32 middle;
    u32 low;
    u32 rate;

    START_BITS(arg1 + 4);
    GET_2_BITS(kind);
    SKIP_BITS(2);
    GET_BITS(high, 3);
    SKIP_BITS(1);
    GET_BITS(middle, 15);
    SKIP_BITS(1);
    GET_BITS(low, 15);
    SKIP_BITS(1);
    SKIP_BITS(1);
    GET_BITS(rate, 22);
    arg0->is_first = kind == 0;
    arg0->time = (high << 28) | (middle << 13) | (low >> 2);
    arg0->rate = rate;
    *arg2 = 12;
}
