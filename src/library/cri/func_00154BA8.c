#include "common.h"

#define GET16(p) ((s16)((p)[1] | ((*(const u16 *)(p) << 8) & ~0xFF)))
#define CLAMP(v)                                                                                             \
    if ((u32)((v) + 0x8000) > 0xFFFF) {                                                                      \
        if ((v) < -32768)                                                                                    \
            v = -32768;                                                                                      \
        else if ((v) > 32767)                                                                                \
            v = 32767;                                                                                       \
    }

extern const s32 D_00417AD8[];

s32 func_00154BA8(const u8 *arg0, s32 arg1, s16 *arg2, s16 *arg3, s16 arg4, s16 arg5, u16 *arg6, s16 arg7,
                  s16 arg8)
{
    const u8 *in = arg0;
    s32 last = arg3[0];
    s32 before = arg3[1];
    s32 value;
    s32 high;
    s32 code;
    s32 i;
    s32 j;

    for (i = 0; i < arg1; i++) {
        s16 scale = GET16(in);
        s32 gain;
        u16 key;
        if (scale & 0x8000)
            return i;
        key = *arg6;
        in += 2;
        gain = ((scale ^ key) & 0x1FFF) + 1;
        *arg6 = (key * arg7 + arg8) & 0x7FFF;
        for (j = 0; j < 32; j += 2) {
            code = (s8)*in++;
            high = code >> 4;
            value = ((arg4 * last + arg5 * before) >> 12) + high * gain;
            CLAMP(value) code = D_00417AD8[code & 15];
            before = last;
            last = value;
            *arg2++ = last;
            value = ((arg4 * last + arg5 * before) >> 12) + code * gain;
            CLAMP(value) before = last;
            last = value;
            *arg2++ = last;
        }
    }
    arg3[0] = last;
    arg3[1] = before;
    return arg1;
}
