/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdBufSup_B0F0 {
    char *data;
    void *sj;
    char *buf;
    int size;
    int xsize;
    char *p0;
} SfdBufSup_B0F0;
typedef struct SfdBufCur_B0F0 {
    char *pos;
    int len;
} SfdBufCur_B0F0;
typedef struct SfdBufAring_B0F0 {
    SfdBufSup_B0F0 sup;
    SfdBufCur_B0F0 ch1;
    int wpos;
    int rpos;
    int wtot;
    int rtot;
} SfdBufAring_B0F0;
typedef struct SfdBufEnt_B0F0 {
    int mode;
    int used;
    int prepFlg;
    int termFlg;
    SfdBufAring_B0F0 aring;
    unsigned char rest[0x74 - 0x40];
} SfdBufEnt_B0F0;
typedef struct SfdPly_B0F0 {
    unsigned char pad[0x1280];
    SfdBufEnt_B0F0 buf[8];
} SfdPly_B0F0;
typedef struct SfdBufAringInf_B0F0 {
    char *buf;
    int size;
    int xsize;
    int len[2];
    char *ptr[2][2];
    int wtot;
    int rtot;
} SfdBufAringInf_B0F0;
int func_00191D58(void *h, int code);
void func_00192010(int *lock);
void func_00192028(int *lock);
int func_0018F7F8(SfdPly_B0F0 *h, int index, SfdBufAringInf_B0F0 *ar)
{
    SfdBufEnt_B0F0 *ents = h->buf;
    SfdBufEnt_B0F0 *ent = &ents[index];
    SfdBufAring_B0F0 *body;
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
    buf = body->sup.buf;
    size = body->sup.size;
    xsize = body->sup.xsize;
    ch0 = body->sup.p0;
    ch1 = body->ch1.pos;
    len = body->ch1.len;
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
    if (wtot >= rtot + len) {
        ar->len[0] = 0;
        ar->ptr[0][0] = 0;
        ar->ptr[0][1] = 0;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else if (wpos < rpos) {
        ar->len[0] = rpos - wpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + wpos : ch0 + wpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + wpos : ch1 + wpos * 2;
        ar->len[1] = 0;
        ar->ptr[1][0] = 0;
        ar->ptr[1][1] = 0;
    } else {
        ar->len[0] = len - wpos;
        ar->ptr[0][0] = (size < 9) ? ch0 + wpos : ch0 + wpos * 2;
        ar->ptr[0][1] = (size < 9) ? ch1 + wpos : ch1 + wpos * 2;
        ar->len[1] = rpos;
        ar->ptr[1][0] = ch0;
        ar->ptr[1][1] = ch1;
    }
    return 0;
}
