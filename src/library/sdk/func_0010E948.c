/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010E8D8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
} Iob_E948;
extern Iob_E948 D_0042C5C0[32];
extern int D_003A30C8;
void _sceFsIobSemaMK(void);
int WaitSema(int);
int SignalSema(int);
int func_0010E948(void)
{
    Iob_E948 *p;
    int n = 0;

    _sceFsIobSemaMK();
    WaitSema(D_003A30C8);
    for (p = D_0042C5C0; p < &D_0042C5C0[32]; p++) {
        if (p->f4) {
            n++;
        }
    }
    SignalSema(D_003A30C8);
    return n;
}
