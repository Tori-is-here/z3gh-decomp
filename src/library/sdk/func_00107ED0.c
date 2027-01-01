/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

typedef struct {
    char p0[0x184];
    int f184;
} MpegSys_ED0;
typedef struct {
    char p0[0x40];
    MpegSys_ED0 *sys;
} Mpeg_ED0;
int func_00107928(Mpeg_ED0 *, int, int);
int func_001077B8(Mpeg_ED0 *, int, int);
int func_00107ED0(Mpeg_ED0 *mp, int a1, int a2)
{
    if (mp->sys->f184 != 3) {
        return func_00107928(mp, a1, a2);
    }
    return func_001077B8(mp, a1, a2);
}
