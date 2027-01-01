/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int ptr;
    int len;
} Ck_F828;
struct Sj_F828;
typedef struct {
    char pad[0x18];
    void (*getck)(struct Sj_F828 *, int, int, Ck_F828 *);
} Vt_F828;
typedef struct Sj_F828 {
    Vt_F828 *vt;
} Sj_F828;
typedef struct {
    signed char used;
    char pad1;
    unsigned short f2;
    Sj_F828 *sj;
    int pad8;
    int id;
    int f10;
} Ent_F828;
typedef struct {
    signed char f0;
    unsigned char id;
    unsigned short f2;
    int f4;
    Ck_F828 ck;
} Item_F828;
typedef struct {
    int count;
    int pad[3];
    Item_F828 items[128];
} Out_F828;
extern Ent_F828 D_003D8F98[32];
void func_0016EF58(void);
void func_0016EF70(void);
void func_00170CA8(int unused, Out_F828 *head)
{
    Ck_F828 chunk;
    Ent_F828 *sjx;
    int j;
    int i;
    Item_F828 *items = head->items;

    j = 0;
    func_0016EF58();
    for (i = 0; i < 32; i++) {
        sjx = &D_003D8F98[i];
        if (sjx->used != 1) {
            continue;
        }
        while (1) {
            if (j == 0x80) {
                goto end;
            }
            sjx->sj->vt->getck(sjx->sj, sjx->id, 0x7FFFFFFF, &chunk);
            if (chunk.len == 0) {
                break;
            }
            items[j].f0 = 0;
            {
                int t = sjx->f10;
                items[j].id = sjx->id;
                items[j].f4 = t;
            }
            items[j].ck = chunk;
            items[j].f2 = sjx->f2;
            j++;
        }
    }
end:
    func_0016EF70();
    head->count = j;
}
