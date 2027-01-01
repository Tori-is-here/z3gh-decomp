/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char *data;
    int len;
} SfdSjChunk_14C8;
typedef struct {
    int pos;
    int pad4;
    unsigned int addr;
    unsigned int size;
} SfdItem_14C8;
typedef struct SfdTim_14C8 SfdTim_14C8;
typedef struct SfdPtsComp_14C8 SfdPtsComp_14C8;
typedef struct M2vPicAtr_14C8 M2vPicAtr_14C8;
struct SfdPtsComp_14C8 {
    int tmpref;
};
typedef struct SfdMpv_14C8 {
    unsigned char pad[0x118];
    SfdPtsComp_14C8 ptscomp;
} SfdMpv_14C8;
typedef enum { SFD_BUF_NONE_14C8 = 8 } SfdBufId_14C8;
typedef struct {
    int prepFlg;
    int termFlg;
    union {
        void *obj;
        struct SfdMpv_14C8 *mpv;
    } hn;
    void *fns;
    SfdBufId_14C8 bufIn;
    int bufOut[3];
    int readTot;
    char pad36[32];
} SfdTrnSlot_14C8;
struct SfdTim_14C8 {
    int x;
};
typedef struct SfdPly_14C8 {
    unsigned char pad0[0xCC0];
    SfdTim_14C8 tim;
    unsigned char padcc4[0x1BE0 - 0xCC4];
    SfdTrnSlot_14C8 trn[3];
} SfdPly_14C8;
char *func_0017F308(char *buf, int len, int mask);
int func_0019CDA8(struct SfdPly_14C8 *h, int index, unsigned int pos, SfdItem_14C8 *out);
int func_00195CB8(SfdTim_14C8 *timer, SfdPtsComp_14C8 *comp, M2vPicAtr_14C8 *pic, SfdItem_14C8 *entry,
                  int newGop);
void func_00195BD0(SfdPly_14C8 *player, M2vPicAtr_14C8 *pic, SfdSjChunk_14C8 *chunk, int *time, int newGop)
{
    SfdTrnSlot_14C8 *slot = &player->trn[2];
    SfdMpv_14C8 *mpv;
    int index;
    char *pos;
    SfdItem_14C8 entry;

    mpv = slot->hn.mpv;
    index = slot->bufIn;
    *time = -1;
    pos = func_0017F308(chunk->data, chunk->len, 4);
    if (pos == 0) {
        return;
    }
    func_0019CDA8(player, index, (unsigned int)pos, &entry);
    if (entry.pos < 0) {
        return;
    }
    *time = func_00195CB8(&player->tim, &mpv->ptscomp, pic, &entry, newGop);
}
