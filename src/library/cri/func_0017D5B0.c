#include "bit_reader.h"

typedef struct System {
    u32 length;
    u32 rate_bound;
    u32 audio_bound;
    u32 video_bound;
    u32 is_fixed;
    u32 is_constrained;
    u32 audio_lock;
    u32 video_lock;
} System;

s32 func_0017E840(u8 *);

void func_0017D5B0(System *arg0, u8 *arg1, s32 *arg2)
{
    u8 *data;
    u32 window;
    u32 word;
    s32 bit;
    u8 *end;
    u8 *last;

    START_BITS(arg1 + 4);
    GET_BITS(arg0->length, 16);
    SKIP_BITS(1);
    GET_BITS(arg0->rate_bound, 22);
    SKIP_BITS(1);
    GET_BITS(arg0->audio_bound, 6);
    GET_BIT(arg0->is_fixed);
    GET_BIT(arg0->is_constrained);
    GET_BIT(arg0->audio_lock);
    GET_BIT(arg0->video_lock);
    SKIP_BITS(1);
    GET_BITS(arg0->video_bound, 5);
    SKIP_BITS(8);
    while (window >> 31) {
        SKIP_BITS(24);
    }
    end = data + ((bit + 7) >> 3);
    last = end - 8;
    *arg2 = last - arg1;
    if (func_0017E840(last) == 0 && func_0017E840(end - 7) == 0x40000) {
        *arg2 += 1;
    }
}
