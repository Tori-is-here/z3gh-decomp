/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdBufSup_0AB7 {
    char *data;
    void *sj;
    char *buf;
    int size;
    int xsize;
    char *p0;
} SfdBufSup_0AB7;
typedef struct SfdBufRing_0AB7 {
    SfdBufSup_0AB7 sup;
    char *dlmpos;
    char *dlmend;
    int wtot;
    int rtot;
} SfdBufRing_0AB7;
typedef struct SfdBufEnt_0AB7 {
    int mode;
    int used;
    int prepFlg;
    int termFlg;
    SfdBufRing_0AB7 ring;
    unsigned char rest[0x74 - 0x38];
} SfdBufEnt_0AB7;
typedef struct SfdPly_0AB7 {
    unsigned char pad0[0x44];
    int pending;
    unsigned char pad1[0x1280 - 0x48];
    SfdBufEnt_0AB7 buf[8];
} SfdPly_0AB7;
int func_00191D58(void *h, int code);
int func_0018F550(void *sj, int id, int len);
void func_0018F3C8(SfdBufRing_0AB7 *body);
int func_0018F278(SfdPly_0AB7 *h, int index, int len, int id)
{
    SfdBufEnt_0AB7 *ents = h->buf;
    SfdBufEnt_0AB7 *ent = &ents[index];
    SfdBufRing_0AB7 *body = &ent->ring;
    void *sj = body->sup.sj;
    int ret = 0;
    int moved;
    int rest;
    if (len == 0) {
        return 0;
    }
    if (ent->used == 0 || sj == 0) {
        return 0;
    }
    moved = func_0018F550(sj, id, len);
    if (moved < len) {
        rest = len - moved;
        if (func_0018F550(sj, id, rest) < rest) {
            ret = func_00191D58(h, 0xFF00040B);
        }
    }
    if (id == 1) {
        if (index == id) {
            func_0018F3C8(body);
        }
        if (body->rtot >= 0) {
            body->rtot += len;
        }
    } else {
        if (body->wtot >= 0) {
            body->wtot += len;
        }
    }
    h->pending = 1;
    return ret;
}
