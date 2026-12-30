/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_old_002B2C20.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
typedef struct SklRec {
    char pad0[0x48];
    unsigned char grown_48[0x1];
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    char pad58[0x120 - 0x58];
    s32 f120;
    char pad124[4];
    s32 f128;
    char pad12C[0x1C8 - 0x12C];
} SklRec;
extern SklRec *g_mode_reset_word_004284C8;
typedef struct SklAct {
    char pad0[0x1C];
    s32 f1C;
    char pad20[0x10];
    s32 f30;
    s32 f34;
} SklAct;
void func_002BB200(SklAct *s);
void func_002BC350(s32 a0)
{
    void **q = (void **)(((char *)g_mode_reset_word_004284C8) + (a0 >> 1) * 8 + 0x18);
    SklRec *r = &g_mode_reset_word_004284C8[a0 >> 1];
    s32 *p = &((s32 *)r)[0x44 / 4];
    s32 v = ((s32 *)r)[0x54 / 4];
    void *t;
    switch (v) {
    case 0:
        p[55] = 0x16;
        p[57] = 0;
        break;

    case 1:
        p[55] = 0x14;
        p[57] = 0;
        break;

    case 2:
        p[55] = 0x16;
        p[57] = 0;
        break;
    }

    t = *q;
    *((s32 *)(((char *)t) + 0x1C)) = (func_002BB200 == NULL) ? (0) : ((s32)func_002BB200);
}
