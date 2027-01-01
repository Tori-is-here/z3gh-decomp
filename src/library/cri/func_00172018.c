#include "common.h"

typedef struct Image {
    s32 unknown_00;
    s32 *pixels;
    s32 stride;
    s32 unknown_0C;
    s32 width;
    s32 height;
} Image;

typedef struct Source {
    const u8 *data;
} Source;

#define PIXEL(n) out[n] = table[source[(n) * 4]];
#define ROW()                                                                                                \
    PIXEL(0)                                                                                                 \
    PIXEL(1) PIXEL(2) PIXEL(3) PIXEL(4) PIXEL(5) PIXEL(6) PIXEL(7) PIXEL(8) PIXEL(9) PIXEL(10) PIXEL(11)     \
        PIXEL(12) PIXEL(13) PIXEL(14) PIXEL(15) source += 64;                                                \
    out += image->stride;

void func_00172018(Source *arg0, Image *arg1, const s32 *arg2)
{
    Image *image = arg1;
    const s32 *table = arg2;
    s32 columns = image->width / 16;
    s32 rows = image->height / 16;
    const u8 *source = arg0->data;
    s32 *pixels = image->pixels;
    s32 i;
    s32 j;

    for (i = 0; i < columns; i++) {
        s32 *out = pixels;
        source += rows * 1024;
        for (j = 0; j < rows; j++) {
            ROW() ROW() ROW() ROW() ROW() ROW() ROW() ROW() ROW() ROW() ROW() ROW() ROW() ROW() ROW() ROW()
        }
        pixels += 16;
    }
}
