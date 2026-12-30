/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_old_0023A890.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#include "m2c_prelude.h"
typedef struct ResourceHeader { u8 pad[0x10]; s32 count; } ResourceHeader;
typedef struct ResourceEntry { u8 pad[8]; s32 type; } ResourceEntry;
typedef struct MotSet {
    u8 *file;
    ResourceHeader *list;
    s32 f8,nA,nB,ready;
    u8 pad[8];
    void *models[64];
    void *descriptors[64];
} MotSet;
extern u8 *D_00427A5C;
extern char D_00422348[];
extern void release_file_request(void *,s32);
extern void *get_resource_header_entry(ResourceHeader *,s32);
extern ResourceEntry *func_001A71D0(ResourceHeader *,s32);
extern s32 strncmp_001287D8(const void *,const void *,s32);
extern void func_0020C760(void *);
extern void *initialize_resource_descriptor(void *,void *);
extern void dispatch_registered_resource_format(void *);
void func_002492D0(s32 idx, s32 bank)
{
    MotSet *e;
    u8 *file;
    s32 n;
    ResourceHeader *sub;
    s32 i;
    ResourceEntry *ent;
    void *m;
    s32 j;
    ResourceEntry *ent2;
    void *m2;
    s32 k;
    ResourceEntry *ent3;
    void *m3;
    {
        s32 a2 = idx * 0x480;
        u32 offset;
        idx = (s32)(D_00427A5C + a2);
        offset = bank * 0x220;
        e = (MotSet *)(offset + idx + 0x50);
    }
    file = e->file;
    if (file != 0) {
        e->file = *((u8 **)(file + 0x40));
        e->list = *((ResourceHeader **)(*((u8 **)(file + 0x40)) + 0x50));
        n = 0;
        dispatch_registered_resource_format(e->list);
        *((u8 **)(file + 0x40)) = 0;
        release_file_request(file, 0);
        e->f8 = 0;
        sub = get_resource_header_entry(e->list, 0);
        dispatch_registered_resource_format(sub);
        for (i = 0; i < sub->count; i++) {
            ent = func_001A71D0(sub, i);
            m = get_resource_header_entry(sub, i);
            if (ent->type >= 0) {
                dispatch_registered_resource_format(m);
            } else if (strncmp_001287D8(m, D_00422348, 4) == 0) {
                func_0020C760(m);
            }
            e->models[n] = m;
            if (ent->type == 1) {
                e->descriptors[n] = initialize_resource_descriptor(e->models[n], 0);
            }
            n++;
        }

        e->nA = n;
        file = get_resource_header_entry(e->list, 1);
        dispatch_registered_resource_format(file);
        for (j = 0; j < *((s32 *)(file + 0x10)); j++) {
            ent2 = func_001A71D0((ResourceHeader *)file, j);
            m2 = get_resource_header_entry((ResourceHeader *)file, j);
            if (ent2->type >= 0) {
                dispatch_registered_resource_format(m2);
            } else if (strncmp_001287D8(m2, D_00422348, 4) == 0) {
                func_0020C760(m2);
            }
            e->models[n] = m2;
            if (ent2->type == 1) {
                e->descriptors[n] = initialize_resource_descriptor(e->models[n], 0);
            }
            n++;
        }

        e->nB = n;
        file = (u8 *)e->list;
        for (k = 2; k < *((s32 *)(file + 0x10)); k++) {
            ent3 = func_001A71D0((ResourceHeader *)file, k);
            m3 = get_resource_header_entry((ResourceHeader *)file, k);
            if (ent3->type >= 0) {
                dispatch_registered_resource_format(m3);
            } else if (strncmp_001287D8(m3, D_00422348, 4) == 0) {
                func_0020C760(m3);
            }
            e->models[n] = m3;
            if (ent3->type == 1) {
                e->descriptors[n] = initialize_resource_descriptor(e->models[n], 0);
            }
            n++;
        }

        e->ready = 1;
    }
}
