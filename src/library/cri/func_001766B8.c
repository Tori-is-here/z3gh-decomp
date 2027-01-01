#include "common.h"

typedef struct Image {
    u8 *data;
    s32 width;
    s32 height;
} Image;

void func_001766B8(Image *arg0, Image *arg1, u8 *arg2)
{
    s32 columns;
    s32 rows;
    u8 *source;
    u8 *out;
    s32 i;
    s32 j;
    s32 k;

    columns = arg0->width / 16;
    rows =
        arg0->height /
        32; /* Set here too, although the loop sets it again: gcc then keeps the loads in front of the loop. */
    source = arg0->data + rows * 384;
    out = arg1->data;
    for (i = 0; i < columns; i++) {
        source = arg0->data + rows * i * 768 + rows * 384;
        out = arg1->data + rows * i * 1024 + 3;
        for (j = 0; j < rows; j++) {
            for (k = 0; k < 256; k++) {
                *out = arg2[*source++];
                out += 4;
            }
            source += 128;
        }
    }
}
