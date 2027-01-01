/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001554B8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* adxf_ChkPrmGfr: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003245.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef signed char Sint8;
typedef signed int Sint32;
typedef unsigned int Uint32;
typedef struct ADXF_PTINFO {
    char _pad[8];
    Sint32 nfile;
} ADXF_PTINFO;
extern ADXF_PTINFO *D_003B8D50[];
extern void ADXERR_CallErrFunc1(const Sint8 *);
extern const Sint8 D_00418160[];
extern const Sint8 D_00418188[];
Sint32 func_00157220(Sint32 ptid, Sint32 flid)
{
    ADXF_PTINFO *info;
    if ((Uint32)ptid >= 0x100) {
        ADXERR_CallErrFunc1(D_00418160);
        return -3;
    }
    info = D_003B8D50[ptid];
    if (info == 0) {
        ADXERR_CallErrFunc1(D_00418160);
        return -3;
    }
    if ((flid < 0) || (flid >= info->nfile)) {
        ADXERR_CallErrFunc1(D_00418188);
        return -3;
    }
    return 0;
}
