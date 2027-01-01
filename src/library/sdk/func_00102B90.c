#include "common.h"

typedef struct Block {
    void *target;
    s32 offset;
    s32 size;
    s32 rest;
    s32 width;
    u8 *first;
    u8 *second;
} Block;

typedef void (*Predict)(Block *);
typedef struct Set {
    u8 *residual;
    u8 *saved;
    u8 *first[4];
    u8 *second[4];
    Predict luma_function[4];
    Predict chroma_function[4];
    Block luma[4];
    Block chroma[4];
    void *output;
    s32 count;
    s32 pad_130[4];
} Set;

typedef struct Decoder {
    u8 pad_000[0x5A0];
    Set sets[2];
    s32 set;
    u8 pad_824[0xC];
    u8 *prediction;
    u8 pad_834[0x48];
    s32 wide;
} Decoder;

typedef struct Picture {
    u8 *data;
    s32 pad_04[3];
    s32 stride;
} Picture;

extern Predict D_003A2E78[];
extern Predict D_003A2E98[];

#define PLACE(block, n, half, rows, line)                                                                    \
    if (half) {                                                                                              \
        if ((line) + ((rows) << shift) >= n) {                                                               \
            s32 size = (n >> shift) - ((line) >> shift) - 1;                                                 \
            (block)->size = size;                                                                            \
            (block)->rest = (rows) - size;                                                                   \
        } else {                                                                                             \
            (block)->size = (rows);                                                                          \
            (block)->rest = 0;                                                                               \
        }                                                                                                    \
    } else {                                                                                                 \
        if ((line) + ((rows) << shift) > n) {                                                                \
            s32 size = (n >> shift) - ((line) >> shift);                                                     \
            (block)->size = size;                                                                            \
            (block)->rest = (rows) - size;                                                                   \
        } else {                                                                                             \
            (block)->size = (rows);                                                                          \
            (block)->rest = 0;                                                                               \
        }                                                                                                    \
    }

void func_00102B90(Decoder *dec, Picture *picture, s32 field, s32 target_field, s32 base, s32 height, s32 x,
                   s32 y, s32 dx, s32 dy, s32 shift, s32 average)
{
    s32 current = dec->set;
    u8 *prediction = dec->prediction;
    s32 index = dec->sets[current].count;
    Block *luma = &dec->sets[current].luma[index];
    Block *chroma = &dec->sets[current].chroma[index];
    s32 left;
    s32 top;
    s32 column;
    s32 row;
    s32 column2;
    s32 row2;
    s32 half_x;
    s32 half_y;
    u8 *first;
    u8 *second;
    u8 *start;
    s32 offset;
    s32 code;
    s32 height2;
    s32 base2;
    s32 cx;
    s32 cy;
    s32 line;

    left = (dx >> 1) + x;
    if (shift != 0)
        top = (dy >> 1) * 2 + base + (y + field);
    else
        top = (dy >> 1) + base + (y + field);
    column = left >> 4;
    row = top >> 4;
    first = picture->data + (column * picture->stride + row) * 384;
    second = picture->data + (column * picture->stride + row + picture->stride) * 384;
    dec->sets[current].first[index] = first;
    half_x = dx & 1;
    dec->sets[current].second[index] = second;
    top -= row * 16;
    luma->offset = left - column * 16;
    luma->target = prediction + ((target_field + base) << 5);
    half_y = dy & 1;
    PLACE(luma, 16, half_y, height, top)
    if (dec->wide == 0) {
        start = dec->sets[dec->set].residual + index * 1536;
        luma->first = start + top * 16;
        luma->second = start + (top * 16 + 768);
    } else {
        luma->first = first + top * 16;
        luma->second = second + top * 16;
        start = first;
    }

    luma->width = 16 << shift;
    base2 = base >> 1;
    cx = dx / 2;
    cy = dy / 2;
    code = (average << 2) | (half_x << 1) | half_y;
    height2 = height >> 1;

    left = (cx >> 1) + (x >> 1);
    if (shift != 0)
        top = (cy >> 1) * 2 + base2 + ((y >> 1) + field);
    else
        top = (cy >> 1) + base2 + ((y >> 1) + field);
    column2 = left >> 3;
    row2 = top >> 3;
    top -= row2 * 8;
    half_x = cx & 1;
    half_y = cy & 1;
    chroma->offset = left - column2 * 8;
    chroma->target = prediction + ((target_field + base2) * 16 + 512);
    PLACE(chroma, 8, half_y, height2, top)
    {
        u8 *from;
        offset = ((column2 - column) * 2 + (row2 - row)) * 384;
        from = start + offset;
        if (dec->wide == 0) {
            chroma->first = from + (top * 8 + 256);
            chroma->second = from + (top * 8 + 1024);
        } else {
            line = top * 8 + 256;
            if ((u32)(offset + line) <= 768)
                chroma->first = first + offset + line;
            else
                chroma->first = second + offset + line - 768;
            chroma->second = second + offset + (top * 8 + 256);
        }
    }
    chroma->width = 8 << shift;
    dec->sets[dec->set].luma_function[index] = D_003A2E78[code];
    dec->sets[dec->set].chroma_function[index] = D_003A2E98[(average << 2) | (half_x << 1) | half_y];
    dec->sets[dec->set].count++;
}
