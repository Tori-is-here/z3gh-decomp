#include "m2c_prelude.h"

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_23A890.c;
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
s32 get_resource_header_entry(s32, s32);
void release_file_request(s32, s32);
extern u8 *D_00427A58;
extern u8 D_004222F0[];
void func_00246890(s32);
s32 func_001A71D0(s32, s32);
s32 strncmp_001287D8(void *, void *, s32);
void func_0020C760(void *);
s32 initialize_resource_descriptor(s32, s32);
void dispatch_registered_resource_format(s32);

typedef struct MotSet {
    u8 *file;
    u8 *list;
    s32 f8;
    s32 nA;
    s32 nB;
    s32 mdl[48];
    s32 obj[52];
} MotSet;

void func_00246890(s32 idx)
{
    MotSet *e;
    u8 *file;
    s32 n;
    u8 *sub;
    s32 i;
    u8 *ent;
    s32 m;
    s32 j;
    u8 *ent2;
    s32 m2;
    s32 k;
    u8 *ent3;
    s32 m3;
    e = (MotSet *)(D_00427A58 + (idx * (sizeof(MotSet))));
    file = e->file;
    if (file == 0) {
    } else {
        e->file = *((u8 **)(file + 0x40));
        e->list = *((u8 **)((*((u8 **)(file + 0x40))) + 0x50));
        n = 0;
        dispatch_registered_resource_format((s32)e->list);
        *((s32 *)(file + 0x40)) = 0;
        release_file_request((s32)file, 0);
        e->f8 = 0;
        sub = (u8 *)get_resource_header_entry((s32)e->list, 0);
        dispatch_registered_resource_format((s32)sub);
        for (i = 0; i < (*((s32 *)(sub + 0x10))); i++) {
            ent = (u8 *)func_001A71D0((s32)sub, i);
            m = get_resource_header_entry((s32)sub, i);
            if ((*((s32 *)(ent + 8))) >= 0) {
                dispatch_registered_resource_format(m);
            } else if (strncmp_001287D8((void *)m, D_004222F0, 4) == 0) {
                func_0020C760((void *)m);
            }
            e->mdl[n] = m;
            if ((*((s32 *)(ent + 8))) == 1) {
                e->obj[n] = initialize_resource_descriptor(e->mdl[n], 0);
            }
            n++;
        }

        e->nA = n;
        file = (u8 *)get_resource_header_entry((s32)e->list, 1);
        dispatch_registered_resource_format((s32)file);
        for (j = 0; j < (*((s32 *)(file + 0x10))); j++) {
            ent2 = (u8 *)func_001A71D0((s32)file, j);
            m2 = get_resource_header_entry((s32)file, j);
            if ((*((s32 *)(ent2 + 8))) >= 0) {
                dispatch_registered_resource_format(m2);
            } else if (strncmp_001287D8((void *)m2, D_004222F0, 4) == 0) {
                func_0020C760((void *)m2);
            }
            e->mdl[n] = m2;
            if ((*((s32 *)(ent2 + 8))) == 1) {
                e->obj[n] = initialize_resource_descriptor(e->mdl[n], 0);
            }
            n++;
        }

        e->nB = n;
        file = e->list;
        for (k = 2; k < (*((s32 *)(file + 0x10))); k++) {
            ent3 = (u8 *)func_001A71D0((s32)file, k);
            m3 = get_resource_header_entry((s32)file, k);
            if ((*((s32 *)(ent3 + 8))) >= 0) {
                dispatch_registered_resource_format(m3);
            } else if (strncmp_001287D8((void *)m3, D_004222F0, 4) == 0) {
                func_0020C760((void *)m3);
            }
            e->mdl[n] = m3;
            if ((*((s32 *)(ent3 + 8))) == 1) {
                e->obj[n] = initialize_resource_descriptor(e->mdl[n], 0);
            }
            n++;
        }
    }
}
