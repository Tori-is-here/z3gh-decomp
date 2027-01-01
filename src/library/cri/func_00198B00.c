/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    unsigned char pad[0x74];
    int picstat;
    int dlmmask;
} SfdMpv_43F8;
typedef struct {
    unsigned char pad[0x1C70];
    SfdMpv_43F8 *mpv;
} SfdPly_43F8;
int func_00198B70(SfdPly_43F8 *player, SfdMpv_43F8 *mpv, int *ok);
int func_0019E0E8(SfdPly_43F8 *player, int cond);
int func_00198B00(SfdPly_43F8 *player)
{
    SfdMpv_43F8 *mpv = player->mpv;
    int flag[4];
    int ready;
    int status;
    status = func_00198B70(player, mpv, flag);
    if (status != 0) {
        return status;
    }
    ready = flag[0];
    mpv->picstat = 2;
    if (ready == 0 || func_0019E0E8(player, 48) == 0) {
        mpv->dlmmask = 192;
    } else {
        mpv->dlmmask = 200;
    }
    return 0;
}
