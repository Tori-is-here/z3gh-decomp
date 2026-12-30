/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/btl_main.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef unsigned char u8;
typedef signed int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef BATTLE_BATTLE_H
#define BATTLE_BATTLE_H
#endif
#ifndef BATTLE_STAGE_H
#define BATTLE_STAGE_H
#endif
void func_001AE120(void *);
void func_001AE120(void *p0)
{
    s32 v;
    s32 off;
    u8 *t2;
    s32 i;
    s32 a2;
    s32 k;
    s32 j;
    u8 *g;
    u8 *p = p0;
    *((s32 *)(p + 0x14)) += (s32)p;
    for (i = 0; i < *((s32 *)(p + 0x10)); i++) {
        k = i * 4;
        off = *((s32 *)(*((u8 **)(p + 0x14)) + k));
        if (((void *)off) != 0) {
            t2 = p + off;
            *((u8 **)(*((u8 **)(p + 0x14)) + k)) = t2;
            v = *((s32 *)(t2 + 0x2C));
            if (v != 0) {
                *((s32 *)(t2 + 0x2C)) = v + ((s32)p);
                for (a2 = 0; a2 < *((s32 *)(t2 + 0x28)); a2++) {
                    j = a2 * 8;
                    g = *((u8 **)(t2 + 0x2C)) + j + 4;
                    if (((void *)(*((s32 *)(*((u8 **)(t2 + 0x2C)) + j + 4)))) != 0) {
                        *((s32 *)g) = ((s32)p) + *((s32 *)(*((u8 **)(t2 + 0x2C)) + j + 4));
                    }
                }
            }
        }
    }

    if (*((s32 *)(p + 0x1C)) == 0) {
        return;
    }
    *((s32 *)(p + 0x1C)) = *((s32 *)(p + 0x1C)) + ((s32)p);
}

#undef AFAB0_LEAF
