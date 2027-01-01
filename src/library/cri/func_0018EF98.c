/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdBufInf_0890 {
    char *data;
    void *sj;
    char *buf;
    int size;
    int xsize;
    char *p0;
} SfdBufInf_0890;
typedef struct SfdBufEnt_0890 {
    int mode;
    int used;
    int prepFlg;
    int termFlg;
    unsigned char u[0x64];
} SfdBufEnt_0890;
typedef struct SfdPly_0890 {
    unsigned char pad[0x1280];
    SfdBufEnt_0890 buf[8];
} SfdPly_0890;
int func_00191D58(void *h, int code);
void func_0018F008(void *body, SfdBufInf_0890 *inf, SfdBufEnt_0890 *ent, int flag);
int func_0018EF98(SfdPly_0890 *h, SfdBufInf_0890 *inf, int index)
{
    SfdBufEnt_0890 *ents = h->buf;
    SfdBufEnt_0890 *ent = &ents[index];
    void *body = ent->u;
    if (ent->mode != 4) {
        return func_00191D58(h, 0xFF000409);
    }
    func_0018F008(body, inf, ent, inf->sj != 0);
    return 0;
}
