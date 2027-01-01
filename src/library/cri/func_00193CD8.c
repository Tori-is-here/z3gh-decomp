/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdSysHd_F5D0 {
    char data[2][176];
    int len[2];
} SfdSysHd_F5D0;
typedef struct SfdRecSys_F5D0 {
    unsigned char pad[0x24];
    SfdSysHd_F5D0 syshd;
} SfdRecSys_F5D0;
typedef struct SfdMpsPrm_F5D0 {
    void *mps;
} SfdMpsPrm_F5D0;
int func_0017CE98(void *mps, char *data, int len, int *consumed, int *flags);
int func_00191D58(void *hn, int code);
int func_00193CD8(void *hn, SfdMpsPrm_F5D0 *prm, SfdRecSys_F5D0 *rec)
{
    int consumed;
    int flags;
    SfdSysHd_F5D0 *txt = &rec->syshd;
    void *mps = prm->mps;
    int r0 = func_0017CE98(mps, txt->data[0], txt->len[0], &consumed, &flags);
    int r1 = func_0017CE98(mps, txt->data[1], txt->len[1], &consumed, &flags);

    if (r0 != 0 || r1 != 0) {
        return func_00191D58(hn, 0xFF000D0D);
    }
    return r1;
}
