#include "common.h"

#define ROUND(x) ((s32)((x) + 0.5))

s32 func_00171FA0(void);

/* Tables for the change from YUV to RGB, in 26.6 fixed point: brightness and alpha, blue, red. */

void func_00175E60(s32 mode, s32 low, s32 high, s16 *first)
{
    s32 scale = func_00171FA0();
    s16 *second = first + 1024;
    s16 *third = first + 2048;
    s32 i;
    s32 range;
    f64 ratio;
    f64 value;
    s16 luma;
    s16 *a;
    s16 *b;
    s16 *c;

    for (i = 0; i < 256; i++) {
        luma = ROUND((f64)(i - 16) * (1.164 * 64));
        a = (s16 *)(i * 8 + (s32)first);
        a[2] = luma;
        a[1] = luma;
        a[0] = luma;
        value = i - 128;
        b = (s16 *)(i * 8 + (s32)second);
        c = (s16 *)(i * 8 + (s32)third);
        b[2] = ROUND(value * (2.017 * 64));
        b[1] = ROUND(value * (-0.392 * 64));
        b[0] = 0;
        b[3] = 0;
        c[2] = 0;
        c[1] = ROUND(value * (-0.813 * 64));
        c[0] = ROUND(value * (1.596 * 64));
        c[3] = 0;
    }
    range = high - low;
    ratio = (f64)scale / (f64)range;
    if (mode == 1) {
        for (i = 0; i < 256; i++) {
            if (i < low) {
                first[i * 4 + 3] = scale << 6;
            } else if (i > high) {
                first[i * 4 + 3] = 0;
            } else {
                first[i * 4 + 3] = (s32)((f64)(range - (i - low)) * ratio) << 6;
            }
        }
    } else {
        for (i = 0; i < 256; i++) {
            if (i < low) {
                first[i * 4 + 3] = 0;
            } else if (i > high) {
                first[i * 4 + 3] = scale << 6;
            } else {
                first[i * 4 + 3] = (s32)((f64)(i - low) * ratio) << 6;
            }
        }
    }
}
