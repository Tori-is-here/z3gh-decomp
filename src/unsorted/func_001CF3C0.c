/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_old_001CBD90.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct Big { char pad[0x8974]; void *tbl[2]; } Big;
extern Big *g_render_data_base;
typedef struct Arg { char pad[0x2c]; int *p; } Arg;
int func_001CF3C0(void *unused, Arg *a) {
    int *p = a->p;
    s8 *f = (s8 *)((char *)g_render_data_base->tbl[p[2]] + p[1] * 0x680 + 0xCBE);
    *f = p[0] ? 0 : 1;
    return 1;
}
