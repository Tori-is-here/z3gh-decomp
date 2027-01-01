/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_00104BE8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_003A0908: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003a0908.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern int func_00104728(void *v, int n);
extern void func_00106A68(void *v);
extern void func_00109738(void *v, char *msg);
extern char D_00414610[];
extern char D_00414638[];
typedef struct {
    char _pad0[0x828];
    int ipu_busy;
    unsigned int ipu_cmd;
    char _pad1[0x20];
    int load_intra_quantiser_matrix;
    int load_non_intra_quantiser_matrix;
} Mpeg;
void func_00106588(Mpeg *v)
{
    v->load_intra_quantiser_matrix = func_00104728(v, 1);
    if (v->load_intra_quantiser_matrix) {
        func_00106A68(v);
        (*(volatile unsigned int *)0x10002000) = 0x50000000;
        v->ipu_cmd = 0x50000000;
        v->ipu_busy = 1;
        func_00106A68(v);
    }
    v->load_non_intra_quantiser_matrix = func_00104728(v, 1);
    if (v->load_non_intra_quantiser_matrix) {
        func_00106A68(v);
        (*(volatile unsigned int *)0x10002000) = 0x58000000;
        v->ipu_cmd = 0x50000000;
        v->ipu_busy = 1;
        func_00106A68(v);
    }
    if (func_00104728(v, 1))
        func_00109738(v, D_00414610);
    if (func_00104728(v, 1))
        func_00109738(v, D_00414638);
}
