/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/battle/char_disp.c;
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
extern void release_pool_block(void *);
extern u8 *D_0042847C;
extern void collect_render_node_graph(s32, s32);
void func_002A50E0(void)
{
    u8 *s0;
    s32 i;
    s32 j;
    s32 k;
    s32 h;
    s0 = D_0042847C;
    if (*((s32 *)(s0 + 0x50)) != 0) {
        for (i = 0; i < *((s32 *)(s0 + 0xC)); i++) {
            for (j = 0; j < *((s32 *)s0); j++) {
                if (*((s32 *)(i * 0x2C + ((s32)(*((u8 ***)(s0 + 0x50)))[j]))) >= 0 &&
                    *((s32 *)(i * 0x2C + (*((u8 ***)(s0 + 0x50)))[j] + 0x1C)) != 0) {
                    collect_render_node_graph(*((s32 *)(i * 0x2C + (*((u8 ***)(s0 + 0x50)))[j] + 0x1C)), 1);
                    *((s32 *)(i * 0x2C + ((s32)(*((u8 ***)(s0 + 0x50)))[j]) + 0x1C)) = 0;
                }
            }
        }

        for (i = 0; i < *((s32 *)(s0 + 0xC)); i++) {
            for (j = 0; j < *((s32 *)s0); j++) {
                if (*((s32 *)(i * 0x2C + ((s32)(*((u8 ***)(s0 + 0x50)))[j]) + 4)) >= 0) {
                    h = *((s32 *)(*((s32 *)(s0 + 0x5c)) + i * 0x30 + 0x10));
                    if (h != 0) {
                        if (h != 0) {
                            collect_render_node_graph(h, 1);
                            *((s32 *)(*((s32 *)(s0 + 0x5c)) + i * 0x30 + 0x10)) = 0;
                            break;
                        }
                    }
                }
            }
        }

        if (((void *)(*((s32 *)(s0 + 0x5c)))) != 0) {
            release_pool_block(*((void **)(s0 + 0x5c)));
            *((s32 *)(s0 + 0x5c)) = 0;
        }
        if (*((s32 *)(s0 + 0x50)) != 0) {
            for (k = 0; k < *((s32 *)s0); k++) {
                if ((*((u8 ***)(s0 + 0x50)))[k] != 0) {
                    release_pool_block((*((u8 ***)(s0 + 0x50)))[k]);
                    (*((u8 ***)(s0 + 0x50)))[k] = 0;
                }
            }

            release_pool_block(*((void **)(s0 + 0x50)));
            *((s32 *)(s0 + 0x50)) = 0;
        }
    }
}
