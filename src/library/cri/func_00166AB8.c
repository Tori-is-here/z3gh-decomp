/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    signed char used, f1, f2, f3;
    int a, b;
    char padC[0x30 - 0xC];
    int f30, f34, f38;
    int pad3C;
} Dtr_5638;
extern Dtr_5638 D_003C7E18[32];
extern char D_0041A928[];
void func_0016EF58(void);
void func_0016EF70(void);
int format_deci2_debug_output(const char *, ...);
Dtr_5638 *func_00166AB8(int a, int b)
{
    Dtr_5638 *d;
    int i;
    func_0016EF58();
    for (i = 0; i < 32; i++) {
        d = &D_003C7E18[i];
        if (d->used == 0) {
            break;
        }
    }

    if (i == 32) {
        format_deci2_debug_output(D_0041A928, 32, 32);
        d = 0;
    } else {
        memset(d, 0, sizeof(Dtr_5638));
        d->f1 = 0;
        d->f38 = 0x40;
        d->a = a;
        d->b = b;
        d->f2 = 0;
        d->f30 = 1;
        d->f34 = 0;
        d->used = 1;
    }
    func_0016EF70();
    return d;
}
extern void (*dtx_urpc_fn[64])(int object, int *data, unsigned int D_00412850);
