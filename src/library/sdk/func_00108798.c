/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_001081F8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char pad0[0x10];
    long pts, dts;
    unsigned long flags;
    long pts2nd, dts2nd;
    unsigned long flags2nd;
} Mp8798;
typedef struct {
    int pad0;
    int width, height, mb_width, mb_height;
    char pad14[0x18 - 0x14];
    long pts, dts;
    int decoded, pct, ps, pseq, pframe, tff, rff;
    int co[6];
    int dw, dh;
} Pic8798;
typedef struct {
    char pad0[8];
    int seq_state;
    char padC[0x8C - 0xC];
    int has_pts_gap;
    long pts_gap;
    int last_pts;
    int half_field;
    long field_count;
    char padA8[0xC0 - 0xA8];
    int first_frame_no;
    int rgb32;
    int co[6];
    int disp_width, disp_height;
    char padE8[0xF0 - 0xE8];
    int image_width, image_height, image_size;
    char padFC[0x100 - 0xFC];
    long ptm;
    int ptm_state;
    char pad10C[0x128 - 0x10C];
    int frame_no;
    char pad12C[0x184 - 0x12C];
    int ps;
    char pad188[0x834 - 0x188];
    int stopped;
    char pad838[0x868 - 0x838];
    Mp8798 *mp;
} Dec8798;
extern char D_004148F8[];
int func_0010CE90(char *, int, const char *, ...);
void func_00109738(Dec8798 *, char *);
void func_00108EC8(Dec8798 *, Pic8798 *);
void func_00108248(Dec8798 *, Pic8798 *);
static __inline__ void ts8798(Dec8798 *dec, Pic8798 *picture, long *pts, long *dts, unsigned long *flags)
{
    if (dec->has_pts_gap && picture->pts < 0 && dec->last_pts >= 0) {
        int count = dec->field_count;
        int odd = count & 1;
        int carry = odd & (dec->pts_gap & 1) & (dec->half_field & 1);
        *pts = dec->last_pts + ((int)((dec->pts_gap * count) >> 1) + carry);
        if (odd & dec->pts_gap) {
            dec->half_field++;
        }
    } else {
        *pts = picture->pts;
    }
    if (dec->ptm_state == 2 && dec->ptm >= 0) {
        *pts = dec->ptm;
        dec->ptm_state = 0;
        dec->ptm = -1;
    }
    *dts = picture->dts;
    *flags = (long)picture->pseq << 8 | (long)picture->pframe << 7 | (long)picture->tff << 6 |
             (long)picture->rff << 5 | (long)picture->ps << 3 | picture->pct;
}
static __inline__ int chk8798(Dec8798 *dec, Pic8798 *picture)
{
    char message[256];
    int fits;
    if (dec->image_height) {
        fits = dec->image_width >= picture->width && dec->image_height >= picture->height;
    } else {
        fits = dec->image_size >= picture->mb_width * picture->mb_height;
    }
    if (!fits) {
        func_0010CE90(message, 256, D_004148F8, picture->width, picture->height);
        func_00109738(dec, message);
    }
    return fits;
}
void func_00108798(Dec8798 *dec, Pic8798 *top, Pic8798 *bottom)
{
    Pic8798 *first;
    Pic8798 *second;
    int topFirst = 0;

    if (dec->ps == 2) {
        first = top;
        second = bottom;
        topFirst = 64;
    } else {
        first = bottom;
        second = top;
    }
    ts8798(dec, first, &dec->mp->pts, &dec->mp->dts, &dec->mp->flags);
    dec->last_pts = dec->mp->pts;
    dec->field_count = 1;
    ts8798(dec, second, &dec->mp->pts2nd, &dec->mp->dts2nd, &dec->mp->flags2nd);
    dec->last_pts = dec->mp->pts2nd;
    dec->field_count = 1;
    dec->disp_width = first->dw;
    dec->mp->flags |= topFirst;
    dec->mp->flags2nd |= topFirst;
    dec->disp_height = first->dh;
    dec->co[0] = first->co[0];
    dec->co[1] = second->co[1];
    dec->co[3] = first->co[3];
    dec->co[4] = second->co[4];
    if (chk8798(dec, top) && top->decoded == 1 && bottom->decoded == 1) {
        top->mb_height *= 2;
        if (dec->rgb32) {
            func_00108EC8(dec, top);
        } else {
            func_00108248(dec, top);
        }
        top->mb_height >>= 1;
        if (dec->seq_state != 2) {
            dec->seq_state = 2;
            dec->first_frame_no = dec->frame_no;
        }
        dec->stopped = 1;
    }
}
