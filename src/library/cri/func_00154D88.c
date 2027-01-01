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

s32 func_00154D88(const u8 *arg0, s32 arg1, s16 *arg2, s16 *arg3, s16 *arg4, s16 *arg5, s16 arg6, s16 arg7,
                  u16 *arg8, s16 arg9, s16 arg10)
{
    const u8 *in = arg0;
    s32 count = arg1 / 2;
    s32 last1 = arg3[0];
    s32 before1 = arg3[1];
    s32 last2 = arg5[0];
    s32 before2 = arg5[1];
    s32 value;
    s32 code1;
    s32 code2;
    s32 i;
    s32 j;
    u8 byte1;
    u8 byte2;
    s32 high2;

    for (i = 0; i < count; i++) {
        s16 scale = GET16(in);
        s32 gain1;
        s32 gain2;
        s32 key1;
        s32 key2;
        if (scale & 0x8000)
            return i * 2;
        key1 = *arg8;
        gain1 = ((scale ^ key1) & 0x1FFF) + 1;
        key2 = (key1 * arg9 + arg10) & 0x7FFF;
        *arg8 = key2;
        scale = GET16(in + 18);
        if (scale & 0x8000)
            return i * 2;
        gain2 = ((scale ^ key2) & 0x1FFF) + 1;
        in += 2;
        *arg8 = (arg9 * key2 + arg10) & 0x7FFF;
        for (j = 0; j < 32; j += 2) {
            byte1 = in[0];
            byte2 = in[18];
            in++;
            code1 = (s8)byte1;
            code2 = (s8)byte2;
            high2 = code2 >> 4;
            value = ((arg6 * last1 + arg7 * before1) >> 12) + (code1 >> 4) * gain1;
            CLAMP(value) before1 = last1;
            last1 = value;
            value = ((arg6 * last2 + arg7 * before2) >> 12) + high2 * gain2;
            CLAMP(value) before2 = last2;
            last2 = value;
            value = (last1 + last2) * 7 / 10;
            CLAMP(value) *arg4++ = value;
            *arg2++ = value;
            code1 = D_00417AD8[code1 & 15];
            code2 = D_00417AD8[code2 & 15];
            value = ((arg6 * last1 + arg7 * before1) >> 12) + code1 * gain1;
            CLAMP(value) before1 = last1;
            last1 = value;
            value = ((arg6 * last2 + arg7 * before2) >> 12) + code2 * gain2;
            CLAMP(value) before2 = last2;
            last2 = value;
            value = (last1 + last2) * 7 / 10;
            CLAMP(value) *arg4++ = value;
            *arg2++ = value;
        }
        in += 18;
    }
    arg3[0] = last1;
    arg3[1] = before1;
    arg5[0] = last2;
    arg5[1] = before2;
    return arg1;
}
