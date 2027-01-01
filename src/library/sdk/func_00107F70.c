/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

typedef struct {
    char p0[0xC4];
    int fC4;
    char p1[0xEC - 0xC8];
    unsigned int fEC;
    int fF0;
    int fF4;
    int fF8;
} MpegSys_F70;
typedef struct {
    char p0[0x40];
    MpegSys_F70 *sys;
} Mpeg_F70;
int func_00107348(Mpeg_F70 *);
int func_00107F70(Mpeg_F70 *mp, unsigned int buf, int mbw, int mbh)
{
    MpegSys_F70 *sys = mp->sys;

    sys->fEC = (buf & 0x0FFFFFFF) | 0x20000000;
    sys->fF4 = mbh * 16;
    sys->fF8 = mbw * mbh;
    sys->fF0 = mbw * 16;
    sys->fC4 = 0;
    return func_00107348(mp);
}
