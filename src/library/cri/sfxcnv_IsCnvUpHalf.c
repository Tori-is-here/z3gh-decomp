/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int pad0;
    int format;
} SfxCnvHn_UH;
extern char D_0041F210[];
void func_001A4390(void *obj, void *info, char *msg);
int sfxcnv_IsCnvUpHalf(SfxCnvHn_UH *hn)
{
    switch (hn->format) {
    case 4097:
        return 0;
    case 33:
    case 257:
        return 1;
    case 17:
    case 49:
    case 65:
    case 241:
        break;
    default:
        func_001A4390(0, 0, D_0041F210);
        break;
    }
    return 0;
}
