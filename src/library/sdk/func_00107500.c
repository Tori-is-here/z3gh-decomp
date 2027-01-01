/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char pad0[0x18];
    long pts, dts;
    int decoded, pct, ps, pseq, pframe, tff, rff;
    int co[6];
    int dw, dh;
} Pic7500;
typedef struct {
    Pic7500 *ref, *prev, *decode, *image;
} Slot7500;
typedef struct {
    char pad0[0xB4];
    int count_i, count_p;
    char padBC[0xFC - 0xBC];
    int set_broken_link;
    char pad100[0x14C - 0x100];
    int pseq;
    char pad150[0x158 - 0x150];
    int dw, dh, pct;
    char pad164[0x184 - 0x164];
    int ps, tff;
    char pad18C[0x194 - 0x18C];
    int rff, pframe;
    char pad19C[0x19C - 0x19C];
    int hoff[3], voff[3];
    int closed_gop, broken_link;
    char pad1BC[0x1C8 - 0x1BC];
    Slot7500 slots[3];
    char pad1F8[0x838 - 0x1F8];
    long pts, dts;
} Dec7500;
int func_00107500(Dec7500 *dec, int second)
{
    Pic7500 *selected;
    Pic7500 *picture = 0;
    int ready = 0;
    int refs_needed = dec->ps == 3 ? 2 : 4;

    if (dec->pct == 3) {
        dec->slots[0].decode = dec->slots[0].image;
        dec->slots[1].decode = dec->slots[1].image;
        dec->slots[2].decode = dec->slots[2].image;
        if (dec->count_i + dec->count_p >= refs_needed) {
            dec->set_broken_link = 0;
            dec->broken_link = 0;
            dec->closed_gop = 0;
        }
        if ((dec->set_broken_link || dec->broken_link) && !dec->closed_gop) {
            dec->slots[0].ref->decoded = 0;
            dec->slots[1].ref->decoded = 0;
            dec->slots[2].ref->decoded = 0;
        }
        dec->set_broken_link = 0;
        dec->broken_link = 0;
        if (dec->ps == 3) {
            if (dec->slots[0].ref->decoded == 1 || dec->closed_gop) {
                if (dec->slots[0].prev->decoded == 1) {
                    ready = 1;
                }
            }
        } else if ((dec->slots[1].ref->decoded == 1 && dec->slots[2].ref->decoded == 1) || dec->closed_gop) {
            if (dec->slots[1].prev->decoded == 1) {
                if (dec->slots[2].prev->decoded == 1) {
                    ready = 1;
                }
            }
        }
    } else {
        if (!second) {
            Pic7500 *tmp;

            tmp = dec->slots[0].ref;
            dec->slots[0].ref = dec->slots[0].prev;
            dec->slots[0].prev = tmp;
            tmp = dec->slots[1].ref;
            dec->slots[1].ref = dec->slots[1].prev;
            dec->slots[1].prev = tmp;
            tmp = dec->slots[2].ref;
            dec->slots[2].ref = dec->slots[2].prev;
            dec->slots[2].prev = tmp;
        }
        dec->slots[0].decode = dec->slots[0].prev;
        dec->slots[1].decode = dec->slots[1].prev;
        dec->slots[2].decode = dec->slots[2].prev;
        if (dec->ps == 3) {
            if (dec->pct != 2 || dec->slots[0].ref->decoded == 1) {
                ready = 1;
            }
        } else {
            selected = dec->ps == 1 ? dec->slots[2].prev : dec->slots[1].prev;
            if (dec->pct != 2 || (second && selected->decoded == 1) ||
                (dec->slots[1].ref->decoded == 1 && dec->slots[2].ref->decoded == 1)) {
                ready = 1;
            }
        }
    }
    switch (dec->ps) {
    case 3:
        picture = dec->slots[0].decode;
        break;
    case 1:
        picture = dec->slots[1].decode;
        break;
    case 2:
        picture = dec->slots[2].decode;
        break;
    }
    picture->decoded = 0;
    picture->pts = dec->pts;
    picture->dts = dec->dts;
    picture->pct = dec->pct;
    picture->ps = dec->ps;
    picture->pseq = dec->pseq;
    picture->pframe = dec->pframe;
    picture->tff = dec->tff;
    picture->rff = dec->rff;
    picture->co[0] = dec->hoff[0];
    picture->co[1] = dec->hoff[1];
    picture->co[2] = dec->hoff[2];
    picture->co[3] = dec->voff[0];
    picture->co[4] = dec->voff[1];
    picture->co[5] = dec->voff[2];
    picture->dw = dec->dw;
    picture->dh = dec->dh;
    return ready;
}
