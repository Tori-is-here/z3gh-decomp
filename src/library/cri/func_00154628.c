#include "common.h"

/* big-endian block header */

#define GET16(p) ((s16)((p)[1] | ((*(const u16 *)(p) << 8) & ~0xFF)))

extern const f32 D_004184C8[];
extern const f32 D_004188C8[];

s32 func_00154628(const u8 *arg0, s32 arg1, s16 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 arg6, s16 arg7)
{
    f32 last1 = arg3[0] << 16;
    f32 before1 = arg3[1] << 16;
    f32 last2 = arg5[0] << 16;
    f32 before2 = arg5[1] << 16;
    f32 first = (arg6 << 4) * (1.0f / 65536.0f);
    f32 second = (arg7 << 4) * (1.0f / 65536.0f);
    f32 value;
    f32 delta1;
    f32 delta2;
    s32 sample;
    s32 code1;
    s32 code2;
    s32 i;
    s32 j;
    const u8 *left;
    const u8 *right = arg0;

    for (i = 0; i < arg1 / 2; i++) {
        s16 scale;
        f32 gain1;
        f32 gain2;
        left = right;
        right += 18;
        scale = GET16(left);
        if (scale & 0x8000)
            return i * 2;
        gain1 = (scale & 0x1FFF) + 1;
        scale = GET16(right);
        if (scale & 0x8000)
            return i * 2;
        gain2 = (scale & 0x1FFF) + 1;
        left += 2;
        right += 2;
        for (j = 0; j < 32; j += 2) {
            code1 = *left++;
            code2 = *right++;
            delta1 = D_004184C8[code1];
            value = first * last1 + second * before1 + delta1 * gain1;
            before1 = last1;
            last1 = value;
            sample = (s32)last1;
            *arg2++ = sample >> 16;
            delta2 = D_004184C8[code2];
            value = first * last2 + second * before2 + delta2 * gain2;
            before2 = last2;
            last2 = value;
            sample = (s32)last2;
            *arg4++ = sample >> 16;
            delta1 = D_004188C8[code1];
            value = first * last1 + second * before1 + delta1 * gain1;
            before1 = last1;
            last1 = value;
            sample = (s32)last1;
            *arg2++ = sample >> 16;
            delta2 = D_004188C8[code2];
            value = first * last2 + second * before2 + delta2 * gain2;
            before2 = last2;
            last2 = value;
            sample = (s32)last2;
            *arg4++ = sample >> 16;
        }
    }
    arg3[0] = (s32)last1 >> 16;
    arg3[1] = (s32)before1 >> 16;
    arg5[0] = (s32)last2 >> 16;
    arg5[1] = (s32)before2 >> 16;
    return arg1;
}
