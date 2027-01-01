/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char *base;
    int width, height, mb_width, mb_height;
    char pad14[0x68 - 0x14];
} Pic5C98;
typedef struct {
    char pad0[0x10C];
    char *frame_buffers[3];
    int alalc[7];
    int h_size, v_size, mb_width, mb_height;
    char pad144[0x14C - 0x144];
    int progressive_sequence, chroma_format, matrix_coefficients;
    char pad158[0x184 - 0x158];
    int picture_structure;
    int pad188;
    int frame_pred_frame_dct;
    char pad190[0x198 - 0x190];
    int progressive_frame;
    char pad19C[0x1F8 - 0x19C];
    Pic5C98 pictures[9];
    char pad5A0[0x858 - 0x5A0];
    int mpeg2;
    char pad85C[0x87C - 0x85C];
    int buffer_mode;
} Dec5C98;
typedef struct {
    int width, height;
    char pad8[0x40 - 8];
    Dec5C98 *sys;
} Mp5C98;
void _alalcFree(int *);
char *func_00108170(Dec5C98 *, int *, unsigned int, int);
static __inline__ char *unc5C98(char *p) { return (char *)(((unsigned int)p & 0x0FFFFFFF) | 0x20000000); }
static __inline__ void fp5C98(Pic5C98 *p0, Pic5C98 *p1, Pic5C98 *p2, Pic5C98 *p3, Pic5C98 *p4, Pic5C98 *p5,
                              Pic5C98 *p6, Pic5C98 *p7, Pic5C98 *p8, char *buffer0, char *buffer1,
                              char *buffer2, int width, int height)
{
    p0->base = buffer0;
    p1->base = buffer1;
    p2->base = buffer2;
    p3->base = buffer0;
    p4->base = buffer1;
    p5->base = buffer2;
    p6->base = buffer0 + width * height / 512 * 384;
    p7->base = buffer1 + width * height / 512 * 384;
    p8->base = buffer2 + width * height / 512 * 384;
}
static __inline__ void ps5C98(Pic5C98 *p, int width, int height)
{
    p->width = width;
    p->height = height;
    p->mb_width = width >> 4;
    p->mb_height = height >> 4;
}
void func_00105C98(Mp5C98 *mp)
{
    Dec5C98 *dec = mp->sys;
    int width, height;
    unsigned int bytes;

    if (!dec->mpeg2) {
        dec->progressive_sequence = 1;
        dec->chroma_format = 1;
        dec->progressive_frame = 1;
        dec->picture_structure = 3;
        dec->frame_pred_frame_dct = 1;
        dec->matrix_coefficients = 5;
    }
    dec->mb_width = (dec->h_size + 15) >> 4;
    dec->mb_height =
        dec->mpeg2 && !dec->progressive_sequence ? (dec->v_size + 31) >> 5 << 1 : (dec->v_size + 15) >> 4;
    height = dec->mb_height << 4;
    width = dec->mb_width << 4;
    if (width == mp->width && height == mp->height) {
        return;
    }
    mp->width = width;
    mp->height = height;
    bytes = (unsigned int)(width * 384 * height) >> 8;
    _alalcFree(dec->alalc);
    dec->frame_buffers[0] = func_00108170(dec, dec->alalc, bytes, 64);
    dec->frame_buffers[1] = func_00108170(dec, dec->alalc, bytes, 64);
    dec->frame_buffers[2] = func_00108170(dec, dec->alalc, bytes, 64);
    if (dec->buffer_mode == 0) {
        fp5C98(&dec->pictures[0], &dec->pictures[1], &dec->pictures[2], &dec->pictures[3], &dec->pictures[4],
               &dec->pictures[5], &dec->pictures[6], &dec->pictures[7], &dec->pictures[8],
               unc5C98(dec->frame_buffers[0]), unc5C98(dec->frame_buffers[1]), unc5C98(dec->frame_buffers[2]),
               mp->width, mp->height);
    } else if (dec->buffer_mode == 1) {
        fp5C98(&dec->pictures[0], &dec->pictures[1], &dec->pictures[2], &dec->pictures[3], &dec->pictures[4],
               &dec->pictures[5], &dec->pictures[6], &dec->pictures[7], &dec->pictures[8],
               dec->frame_buffers[0], dec->frame_buffers[1], dec->frame_buffers[2], mp->width, mp->height);
    }
    ps5C98(&dec->pictures[0], width, height);
    ps5C98(&dec->pictures[1], width, height);
    ps5C98(&dec->pictures[2], width, height);
    ps5C98(&dec->pictures[3], width, height / 2);
    ps5C98(&dec->pictures[4], width, height / 2);
    ps5C98(&dec->pictures[5], width, height / 2);
    ps5C98(&dec->pictures[6], width, height / 2);
    ps5C98(&dec->pictures[7], width, height / 2);
    ps5C98(&dec->pictures[8], width, height / 2);
}
