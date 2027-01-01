#include "common.h"

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001554B8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
extern char D_003CF7B8[];
extern const char D_0041B548[];
extern const char D_0041B588[];
u32 strlen_001284F0(const char *);
s32 sprintf_00127DD8(char *, const char *, ...);
void func_0016BC30(s32, const char *);
s64 strtoul(const char *, const char **, s32);
s64 func_0016BC60(const char *text, const char **end, s32 base) { return strtoul(text, end, base); }
s32 func_0016BC78(const char *arg0, s32 *arg1)
{
    const char *text;
    s32 value;
    if (strlen_001284F0(arg0) != 17) {
        sprintf_00127DD8(D_003CF7B8, D_0041B548, arg0);
        func_0016BC30(0, D_003CF7B8);
    }
    if (arg0[8] != 46) {
        sprintf_00127DD8(D_003CF7B8, D_0041B588, arg0);
        func_0016BC30(0, D_003CF7B8);
    }
    text = arg0;
    value = func_0016BC60(arg0, &text, 16);
    if (*text != 0)
        text++;
    if (arg1 != 0)
        *arg1 = func_0016BC60(text, &text, 16);
    return value;
}
