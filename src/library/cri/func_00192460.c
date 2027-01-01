/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdMpsPrm_DD58 {
    void *mps;
} SfdMpsPrm_DD58;
typedef struct SfdPly_DD58 {
    unsigned char pad[0x1C2C];
    int prm;
} SfdPly_DD58;
int func_00193238(SfdPly_DD58 *hn, unsigned char *addr, int len, int total);
int func_0017CE98(void *mps, unsigned char *data, int len, int *consumed, int *flags);
int func_00191D58(void *hn, int code);
void func_00193918(SfdPly_DD58 *hn, void *mps, unsigned char *addr, int len);
int func_0018FF48(SfdPly_DD58 *hn);
int func_0018FF68(SfdPly_DD58 *hn);
void func_00193220(SfdPly_DD58 *hn);
void func_00192600(SfdPly_DD58 *hn, unsigned char *buf, int size, int *skip);
int func_001927A8(SfdPly_DD58 *hn, unsigned char *data, int len, int *used, int *result);
int func_00192460(SfdPly_DD58 *hn, unsigned char *addr, int len, int *used, int total)
{
    SfdMpsPrm_DD58 *prm;
    void *mps;
    int ret;
    struct {
        int hdrLen;
        int flags;
        int skip;
        int copied;
        int result;
    } v;

    *used = 0;
    prm = (SfdMpsPrm_DD58 *)hn->prm;
    mps = prm->mps;
    ret = 0;
    if (func_00193238(hn, addr, len, total) == 0) {
        return ret;
    }
    if (func_0017CE98(mps, addr, len, &v.hdrLen, &v.flags) != 0) {
        ret = func_00191D58(hn, 0xFF000D03);
    }
    if (v.flags & 0x20000) {
        func_00193918(hn, mps, addr, len);
    }
    if (v.flags == 0x80000 && func_0018FF48(hn) != 0) {
        func_00193220(hn);
        *used = 4;
    } else if (v.flags == 0x80000 && func_0018FF68(hn) != 0) {
        *used = 4;
    } else if (v.flags == 0) {
        func_00192600(hn, addr, len, &v.skip);
        *used = v.skip;
    } else if (!(v.flags & 0x40000)) {
        ret = func_00191D58(hn, 0xFF000D05);
    } else {
        ret = func_001927A8(hn, addr + v.hdrLen, len - v.hdrLen, &v.copied, &v.result);
        if (v.result == 1) {
            *used = v.hdrLen + v.copied;
        }
    }
    return ret;
}
