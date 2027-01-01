#include "common.h"

typedef struct Color {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} Color;

void func_00176130(Color *arg0, u8 arg1, u8 arg2, u8 arg3)
{
    Color *blues = arg0 + 256;
    Color *reds = arg0 + 512;
    s32 i;
    f64 value;
    f64 distance;
    s16 level;

    for (i = 0; i < 256; i++) {
        value = i - 128;
        blues[i].c = value * 129.088 + 0.5;
        blues[i].b = value * -25.088 + 0.5;
        blues[i].a = 0;
        blues[i].d = 0;
        reds[i].c = 0;
        reds[i].b = value * -52.032 + 0.5;
        reds[i].a = value * 102.144 + 0.5;
        reds[i].d = 0;
    }
    for (i = 0; i < 9; i++) {
        Color *color = &arg0[i];
        color->c = 0;
        color->b = 0;
        color->a = 0;
        color->d = arg1;
    }
    for (i = 9; i < 134; i++) {
        Color *color = &arg0[i];
        distance = i - 16.0;
        level = (distance < 0.0) ? 0 : (distance > 255.0) ? 37833 : distance * 64.0 * (255.0 / 110.0) + 0.5;
        color->c = level;
        color->b = level;
        color->a = level;
        color->d = arg2 << 6;
    }
    for (i = 134; i < 256; i++) {
        Color *color = &arg0[i];
        distance = 251.0 - i;
        level = (distance < 0.0) ? 0 : (distance > 255.0) ? 37833 : distance * 64.0 * (255.0 / 110.0) + 0.5;
        color->c = level;
        color->b = level;
        color->a = level;
        color->d = arg3 << 6;
    }
}
