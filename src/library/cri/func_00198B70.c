/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int w[11];
} SfdTimState_4468;
typedef struct {
    int valid;
    int pad4[2];
    SfdTimState_4468 stamp;
    unsigned char user[0x200];
    int size;
} SfdRecVideo_4468;
typedef struct {
    void *data;
    int len;
} SfdSjChunk_4468;
typedef struct {
    void *handle;
} SfdMpv_4468;
typedef struct {
    unsigned char pad[0xCFC];
    SfdTimState_4468 state;
} SfdPly_4468;
SfdRecVideo_4468 *func_00198C68(SfdPly_4468 *player);
int func_00180858(void *handle, SfdSjChunk_4468 *chunk, int *out);
int func_00191D58(SfdPly_4468 *player, int code);
int func_00198B70(SfdPly_4468 *player, SfdMpv_4468 *mpv, int *ok)
{
    SfdRecVideo_4468 *picture;
    SfdSjChunk_4468 chunk;
    unsigned char *user;
    int out[4];
    *ok = 0;
    picture = func_00198C68(player);
    if (picture == 0)
        return 0;
    if (picture->valid == 0)
        return 0;
    player->state = picture->stamp;
    user = picture->user;
    chunk.data = user;
    chunk.len = *(int *)(user + 0x200);
    if (func_00180858(mpv->handle, &chunk, out) != 0)
        return func_00191D58(player, 0xFF000F1B);
    *ok = 1;
    return 0;
}
