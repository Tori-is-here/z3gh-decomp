/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int f0, f4;
    char *buf;
    int size;
    int xsize;
    char *p0;
    char *ch1pos;
    int ch1len;
    int wpos;
    int rpos;
    int wtot;
    int rtot;
} SfdBufAring;
typedef struct {
    int f0;
    int used;
    int f8, fc;
    SfdBufAring aring;
    int pad[13];
} SfdBufEnt;
typedef struct {
    char *buf;
    int size;
    int xsize;
    int len[2];
    char *ptr[2][2];
    int wtot;
    int rtot;
} SfdBufAringInf;
typedef struct {
    char pad[0x1280];
    SfdBufEnt buf[1];
} SfdPly;
int func_00191D58(SfdPly *, int);
void func_00192010(int *);
void func_00192028(int *);
int func_0018FA98(SfdPly *h, int index, SfdBufAringInf *ar)
{
    SfdBufEnt *ents = h->buf;
    SfdBufEnt *ent = &ents[index];
    SfdBufAring *body;
    int lock;
    char *buf;
    char *ch0;
    char *ch1;
    int size;
    int xsize;
    int len;
    int wpos;
    int rpos;
    int wtot;
    int rtot;
    if (ent->used == 0) {
        return func_00191D58(h, 0xFF000401);
    }
    body = &ent->aring;
    func_00192010(&lock);
    buf = body->buf;
    size = body->size;
    xsize = body->xsize;
    ch0 = body->p0;
    ch1 = body->ch1pos;
    len = body->ch1len;
    wpos = body->wpos;
    rpos = body->rpos;
    wtot = body->wtot;
    rtot = body->rtot;
    func_00192028(&lock);
    ar->buf = buf;
    ar->size = size;
    ar->xsize = xsize;
    ar->wtot = wtot;
    ar->rtot = rtot;
    if (rtot >= wtot) {
        ar->len[0] = 0;
        ar->ptr[0][0] = 0;
        ar->ptr[0][1] = 0;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else if (rpos < wpos) {
        ar->len[0] = wpos - rpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + rpos : ch0 + rpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + rpos : ch1 + rpos * 2;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else {
        ar->len[0] = len - rpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + rpos : ch0 + rpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + rpos : ch1 + rpos * 2;
        ar->len[1] = wpos;
        ar->ptr[1][0] = ch0;
        ar->ptr[1][1] = ch1;
    }
    return 0;
}
