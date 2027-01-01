/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc/kfiv_sprintf.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libc/stdio/sprintf.c, MIT); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

int _sprintf_r(void *ptr, int str, int fmt, ...)
{
    char buf[0x60];
    char *va = (char *)__builtin_next_arg(fmt) - 40;
    int n;
    *(int *)(buf + 0x0) = str;
    *(int *)(buf + 0x8) = 0x7FFFFFFF;
    *(short *)(buf + 0xC) = 0x208;
    *(int *)(buf + 0x10) = str;
    *(int *)(buf + 0x14) = 0x7FFFFFFF;
    *(int *)(buf + 0x54) = (int)ptr;
    n = vfprintf(buf, fmt, va);
    *(char *)(*(int *)(buf + 0x0)) = 0;
    return n;
}
