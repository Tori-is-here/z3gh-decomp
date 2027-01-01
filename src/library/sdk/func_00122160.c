/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* atol: from newlib 1.10.0 (sourceware.org) (libc/stdlib/atol.c, BSD-style, notices in LICENSES/THIRD_PARTY.md); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

long func_00129D78(const char *__n, char **__end_PTR, int __base);
long func_00122160(const char *s) { return func_00129D78(s, ((void *)0), 10); }
