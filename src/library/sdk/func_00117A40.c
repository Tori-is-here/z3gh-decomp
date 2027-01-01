/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libpad_00117A70.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern u32 D_00430800[];
extern u8 D_004305C0[];
extern void *D_00430884;
extern int D_00430880;
int disable_interrupts(void);
int enable_interrupts(void);
int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int, void *, int, void *, void *);
void *func_00117A40(void *cb)
{
    void *old;
    u32 *p;
    int intr;

    old = D_00430884;
    if (cb == 0) {
        p = D_00430800;
        p[0] = 0x18;
        D_00430884 = 0;
        p[1] = 0;
        while (sceSifCallRpc(D_004305C0, 1, 0, p, 0x80, p, 0x80, 0, 0) < 0)
            ;
        return old;
    }
    if (old == 0) {
        p = D_00430800;
        p[0] = 0x18;
        p[1] = 1;
        while (sceSifCallRpc(D_004305C0, 1, 0, p, 0x80, p, 0x80, 0, 0) < 0)
            ;
    }
    intr = disable_interrupts();
    __asm__ volatile("sw $28, %0" : "=m"(D_00430880));
    D_00430884 = cb;
    if (intr == 1) {
        enable_interrupts();
    }
    return old;
}
