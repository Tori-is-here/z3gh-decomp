/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00336F48: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00336e88.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef struct StmObjVtbl {
    void *unk00[3];
    void (*destroy)(void *obj);
    void *unk10[4];
    void (*setBuf)(void *obj, int idx, void *desc);
} StmObjVtbl;
typedef struct StmObj {
    StmObjVtbl *vt;
} StmObj;
typedef struct StmEnt {
    char used;
    void *f4;
    StmObj *obj;
    void *sjx;
    char *buf;
    int bufSize;
} StmEnt;
extern int D_003D08D0;
extern int D_003D08D4;
extern int D_003D08D8;
extern void *D_003D08DC;
extern char *D_003D08E0;
extern char D_003D08E4;
extern StmEnt D_003D0920[];
extern void format_deci2_debug_output(const char *fmt, ...);
extern void *memset(void *dst, int c, int n);
extern char D_0041BEA0[];
extern char D_0041BEE8[];
extern char D_0041BF18[];
extern char D_0041BF48[];
extern char D_0041BF80[];
extern char D_0041BFB0[];
extern char D_0041BFE8[];
extern char D_003D0C20[];
extern void *func_00112598(int size);
extern void *func_00170888(int mode, char *buf, int size);
extern StmObj *func_0016FDB0(int mode, char *buf, int size);
extern void *func_00171180(StmObj *obj, void *uni, int mode);
void ps2rna_init_psj(void)
{
    StmEnt *e;
    char *buf;
    int i;
    if (D_003D08D8 == 0) {
        D_003D08D0 = 16;
        D_003D08D4 = 0x41000;
    }
    if (D_003D08DC == 0) {
        D_003D08DC = func_00112598(D_003D08D4 + 0x40);
        if (D_003D08DC == 0) {
            format_deci2_debug_output(D_0041BEA0, D_003D08D4 + 0x40);
            for (;;)
                ;
        }
        format_deci2_debug_output(D_0041BEE8, D_003D08D4 + 0x40, D_003D08DC);
        D_003D08E0 = (char *)(((int)D_003D08DC + 0x40) & ~0x3F);
        D_003D08E4 = 1;
    }
    memset(D_003D0920, 0, 0x300);
    buf = D_003D08E0;
    for (i = 0; i < D_003D08D0; i++) {
        e = &D_003D0920[i];
        e->used = 0;
        if ((int)buf & 0x3F) {
            format_deci2_debug_output(D_0041BF18);
            for (;;)
                ;
        }
        e->f4 = func_00170888(1, buf, 0x100);
        buf += 0x100;
        if (e->f4 == 0) {
            format_deci2_debug_output(D_0041BF48);
            for (;;)
                ;
        }
        if ((int)buf & 0x3F) {
            format_deci2_debug_output(D_0041BF80);
            for (;;)
                ;
        }
        e->obj = func_0016FDB0(1, D_003D0C20 + i * 0x100, 0x100);
        if (e->obj == 0) {
            format_deci2_debug_output(D_0041BFB0);
            for (;;)
                ;
        }
        e->buf = buf;
        e->bufSize = 0x4000;
        e->obj->vt->setBuf(e->obj, 0, &e->buf);
        buf += 0x4000;
        e->sjx = func_00171180(e->obj, e->f4, 1);
        if (e->sjx == 0) {
            format_deci2_debug_output(D_0041BFE8);
            for (;;)
                ;
        }
    }
}
