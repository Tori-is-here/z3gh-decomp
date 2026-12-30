/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/story/evt_scrp.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef MENU_MENU_H
#define MENU_MENU_H
#endif
extern s32 *D_00428480;
extern s8 D_0046A5D6[];
extern s8 D_004C6F10[];
extern s32 func_002A7A50(s32);
extern void func_002A7430(s32);
void func_002AC930(void);
extern void func_002BC950(s32, char *, s32, s32, s32);
extern void func_002BC660();
extern void func_002BC3E0(s32, void *, void *, s32);
extern void func_002AC930(void);
extern char D_004C6F39[];
void func_002ACA20(s32 *a0)
{
    s32 *g = D_00428480;
    if (func_002A7A50(g[0xA0 / 4]) == 0) {
        func_002BC950(0x5000, D_004C6F39, 0, 0x601000, 0);
        func_002BC660(0, D_0046A5D6[0], D_004C6F10[0], D_004C6F39);
        if (*(((char *)g) + 0xC4) == 1) {
            func_002BC3E0(0, ((char *)g) + 0xA4, ((char *)g) + 0xA8, 0);
        } else {
            func_002BC3E0(0, ((char *)g) + 0xA4, 0, 0);
        }
        func_002A7430(0);
        a0[0x1C / 4] = (s32)((func_002AC930 == 0) ? (0) : (func_002AC930));
    }
}
