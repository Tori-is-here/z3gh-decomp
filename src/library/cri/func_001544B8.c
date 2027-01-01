#include "common.h"

/* big-endian block header */

#define GET16(p) ((s16)((p)[1] | ((*(const u16 *)(p) << 8) & ~0xFF)))

extern const f32 D_004184C8[];
extern const f32 D_004188C8[];

s32 func_001544B8(const u8 *arg0, s32 arg1, s16 *arg2, s16 *arg3, s16 arg4, s16 arg5)
{
    f32 last = arg3[0] << 16;
    f32 before = arg3[1] << 16;
    f32 first = (arg4 << 4) * (1.0f / 65536.0f);
    f32 second = (arg5 << 4) * (1.0f / 65536.0f);
    f32 value;
    f32 delta;
    s32 i;
    s32 j;

    for (i = 0; i < arg1; i++) {
        s16 scale = GET16(arg0);
        f32 gain;
        if (scale & 0x8000)
            return i;
        gain = (scale & 0x1FFF) + 1;
        arg0 += 2;
        for (j = 30; j >= 0; j -= 2) {
            s32 code = *arg0++;
            value = first * last + second * before;
            before = last;
            delta = D_004184C8[code];
            last = value + delta * gain;
            *arg2++ = (s32)last >> 16;
            delta = D_004188C8[code];
            value = first * last + second * before + delta * gain;
            before = last;
            last = value;
            *arg2++ = (s32)last >> 16;
        }
    }
    arg3[0] = (s32)last >> 16;
    arg3[1] = (s32)before >> 16;
    return arg1;
}
