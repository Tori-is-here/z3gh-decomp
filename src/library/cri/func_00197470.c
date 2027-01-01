/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 w[11];
} Sfd2C_x00192D68;
void func_00197470(s32 a0)
{
    Sfd2C_x00192D68 *s = (Sfd2C_x00192D68 *)(a0 + 0xD80);
    Sfd2C_x00192D68 *d = (Sfd2C_x00192D68 *)(a0 + 0xDAC);

    if (s->w[9] < *(s32 *)(a0 + 0xDFC)) {
        *d = *s;
    }
}
