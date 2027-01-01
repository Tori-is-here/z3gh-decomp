/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* atoi: from https://github.com/nathanialf/ico-pc (sce/libc/stdlib/atoi.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

long func_00129D78(const char *s, char **ptr, int base);
int func_00122138(void *str) { return (int)func_00129D78(str, 0, 0xA); }
