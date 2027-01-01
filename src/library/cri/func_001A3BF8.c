/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    unsigned char pad[0x30];
    void *ahn;
    int pad34;
    unsigned int compo;
} SfxCnvTbl_F018;
int func_001A38C0(void *ahn);
int func_001A3BF8(SfxCnvTbl_F018 *tbl, unsigned int compo)
{
    int ret = 1;
    if (tbl->compo == 100)
        return 0;
    if (tbl->compo == compo) {
        switch (compo) {
        case 2:
            if (func_001A38C0(tbl->ahn) == 1)
                break;
        case 1:
        case 3:
        case 21:
        case 22:
            ret = 0;
            break;
        case 0:
            break;
        case 11 ... 13:
            ret = 1;
            break;
        case 1000: /* far case: keeps the compare tree instead of a jump table */
        default:
            break;
        }
    }
    return ret;
}
