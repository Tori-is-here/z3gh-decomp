#include "common.h"

typedef struct Image {
    u8 *pixels;
    s32 width;
    s32 height;
} Image;

void func_001764F8(Image *arg0)
{
    s32 columns = arg0->width / 16;
    s32 rows = arg0->height / 32;
    u8 *pixels = arg0->pixels;
    s32 i;
    s32 j;
    s32 k;
    s32 n;

    for (n = 0; n < columns; n++) {
        u8 *target = pixels + 3;
        u8 *source = target + rows * 1024 - 1;
        for (i = 0; i < rows; i++)
            for (j = 0; j < 16; j++)
                for (k = 0; k < 16; k++) {
                    *target = (*source >> 1) + 1;
                    source += 4;
                    target += 4;
                }
        pixels += rows * 2048;
    }
}
