#include "common.h"

typedef struct Image {
    u8 *data;
    s32 width;
    s32 height;
} Image;

typedef struct Target {
    u8 *data;
    s32 unknown_04;
    s32 unknown_08;
    s32 stride;
} Target;

void func_001765A8(Image *arg0, Target *arg1, u8 *arg2)
{
    s32 columns;
    s32 rows;
    s32 stride;
    u8 *source;
    u8 *out;
    s32 i;
    s32 j;
    s32 k;
    s32 l;

    columns = arg0->width / 16;
    rows =
        arg0->height /
        32; /* Set here too, although the loop sets it again: gcc then keeps the loads in front of the loop. */
    source = arg0->data + rows * 384;
    stride = arg1->stride;
    for (i = 0; i < columns; i++) {
        source = arg0->data + rows * i * 768 + rows * 384;
        for (j = 0; j < rows; j++) {
            out = arg1->data + i * 64 + j * stride * 16 + 3;
            for (k = 0; k < 16; k++) {
                for (l = 0; l < 16; l++) {
                    *out = arg2[*source++];
                    out += 4;
                }
                out += stride - 64;
            }
            source += 128;
        }
    }
}
