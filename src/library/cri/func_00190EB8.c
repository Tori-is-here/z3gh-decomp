#include "common.h"

typedef struct Out {
    u8 pad_00[8];
    const char *name;
    u8 pad_0C[8];
    s32 width;
    s32 height;
    s32 rate;
    s32 fps;
    s32 size;
} Out;

u8 *func_0017F308(u8 *, s32, s32);

extern const s32 D_0041E958[];
extern const char D_0041EB80[];

s32 func_00190EB8(u8 *arg0, s32 arg1, Out *arg2)
{
    u8 *data;
    s32 skip;

    while (arg1 > 0) {
        u8 a, b, c, e, f, g, h;
        u32 fps;
        u32 aspect;
        u8 d;
        data = func_0017F308(arg0, arg1, 64);
        if (data == 0)
            return 0;
        skip = data - arg0;
        skip++;
        arg1 -= skip;
        arg0 += skip;
        a = data[4];
        b = data[5];
        c = data[6];
        fps = data[7];
        aspect = fps >> 4;
        fps &= 15;
        e = data[8];
        f = data[9];
        g = data[10];
        h = data[11];
        if (aspect != 0 && (u8)(fps - 1) < 8 && (u8)((g >> 5) & 1) != 0) {
            arg2->width = (a << 4) | (b >> 4);
            arg2->height = ((b & 15) << 8) | c;
            if (arg2->rate == 0)
                arg2->rate = ((e << 10) | (f << 2) | (g >> 6)) * 50;
            arg2->fps = D_0041E958[fps];
            arg2->name = D_0041EB80;
            arg2->size = (((g & 31) << 5) | (h >> 3)) << 11;
            break;
        }
    }
    return 1;
}
