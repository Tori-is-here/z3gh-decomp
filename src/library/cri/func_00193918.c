/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdSysHd_F210 {
    char data[2][176];
    int len[2];
} SfdSysHd_F210;
typedef struct SfdRecSys_F210 {
    int valid;
    unsigned char pad[0x24 - 4];
    SfdSysHd_F210 syshd;
} SfdRecSys_F210;
typedef struct MpsSys_F210 {
    int u0;
    int u1;
    int audioBound;
    int videoBound;
    int tail[4];
} MpsSys_F210;
typedef struct SfdPly_F210 {
    int dummy;
} SfdPly_F210;
SfdRecSys_F210 *func_00193D78(SfdPly_F210 *hn);
void func_0017EAA8(void *mps, MpsSys_F210 *sys);
void func_0017C8F8(void *dst, void *src, int n);
void func_00193918(SfdPly_F210 *hn, void *mps, unsigned char *data, int len)
{
    SfdRecSys_F210 *rec;
    SfdSysHd_F210 *txt;
    char *dst;
    MpsSys_F210 sys;
    int n;

    rec = func_00193D78(hn);
    if (rec == 0 || rec->valid != 0) {
        return;
    }
    func_0017EAA8(mps, &sys);
    n = len > 176 ? 176 : len;
    txt = &rec->syshd;
    if (sys.videoBound > 0) {
        txt->len[0] = n;
        dst = txt->data[0];
    } else if (sys.audioBound > 0) {
        txt->len[1] = n;
        dst = txt->data[1];
    } else {
        return;
    }
    func_0017C8F8(dst, (char *)data, n);
}
