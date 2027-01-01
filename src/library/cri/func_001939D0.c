/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdMpsPrm_2C8 {
    void *mps;
} SfdMpsPrm_2C8;
typedef struct SfdPly_2C8 {
    unsigned char pad[0x1C2C];
    void *trn1mps;
    unsigned char pad2[0x214];
    SfdMpsPrm_2C8 prm;
} SfdPly_2C8;
void *func_0017EF90(void);
int func_0017EE20(void *mps, void (*fn)(void *, int), void *obj);
void func_00193A98(SfdMpsPrm_2C8 *prm);
void func_00193B08(void *hn, int code);
int func_00193B70(void *mps);
int func_00191D58(void *hn, int code);
void func_001939D0(SfdPly_2C8 *hn)
{
    SfdMpsPrm_2C8 *prm = &hn->prm;
    void *mps;
    hn->trn1mps = prm;
    func_00193A98(prm);
    mps = func_0017EF90();
    if (mps == 0) {
        func_00191D58(hn, 0xFF000D08);
    } else if (func_0017EE20(mps, func_00193B08, hn) != 0) {
        func_00193B70(mps);
        func_00191D58(hn, 0xFF000D09);
    } else if (prm || hn) {
        prm->mps = mps;
    } else {
        prm->mps = mps;
    }
}
