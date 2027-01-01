/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdSlot_FCC0 {
    void *data;
    int len;
} SfdSlot_FCC0;
typedef struct SfdPool_FCC0 {
    char *base;
    int count;
    int size;
    SfdSlot_FCC0 slot[18];
} SfdPool_FCC0;
typedef struct SfdMpv_FCC0 {
    unsigned char pad[0xF2C];
    SfdPool_FCC0 pool;
} SfdMpv_FCC0;
typedef struct SfdPly_FCC0 {
    unsigned char pad0[0x2C];
    int nfrm;
    unsigned char pad1[0x1C70 - 0x30];
    SfdMpv_FCC0 *mpv;
} SfdPly_FCC0;
int func_00191F78(SfdPly_FCC0 *player, char *base, int count, int size);
int func_00191D58(void *hn, int code);
void func_001985A8(SfdPool_FCC0 *pool);
int func_001943C8(SfdPly_FCC0 *player, char *base, int count, int size)
{
    SfdMpv_FCC0 *mpv;
    SfdPool_FCC0 *pool;
    int i;

    if (func_00191F78(player, base, count, size) != 0) {
        return func_00191D58(0, 0xFF000185);
    }
    mpv = player->mpv;
    pool = &mpv->pool;
    if (base == 0 || count == 0 || size == 0) {
        func_001985A8(pool);
        return 0;
    }
    if (count < player->nfrm + 4) {
        return func_00191D58(player, 0xFF000F1D);
    }
    pool->base = base;
    i = 0;
    pool->slot[0].data = base;
    base += size;
    pool->count = count;
    count -= 2;
    pool->slot[1].data = base;
    base += size;
    pool->size = size;
    pool->slot[0].len = 0;
    pool->slot[1].len = 0;
    for (; i < (count < 17 ? count : 16); i++) {
        pool->slot[i + 2].len = 0;
        pool->slot[i + 2].data = base;
        base += size;
    }
    return 0;
}
