/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

int func_00198EA0(void *player);
int func_00194840(char *player)
{
    int limit = *(int *)(player + 0x9FC);
    int size = *(int *)(player + 0x2C);

    if (limit == -1) {
        limit = size;
    }
    if (size < limit) {
        limit = size;
    }
    if (func_00198EA0(player) < limit) {
        return 0;
    }
    return 1;
}
