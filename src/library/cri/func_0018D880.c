/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sfadxt_IsEndDecinfo: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00349d38.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int ADXT_GetStat(void *hn);
int func_0018D880(void *hn)
{
    if ((unsigned int)ADXT_GetStat(hn) < 2)
        return 0;
    return 1;
}
