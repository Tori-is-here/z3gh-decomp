/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libdma/kfiv_libdma.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libdma/libdma.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

typedef struct {
    unsigned char mfd;
    unsigned char sts;
    unsigned char std;
    unsigned char rcyc;
    unsigned short cde;
    unsigned short cpc;
    unsigned short sqwc;
    unsigned short tqwc;
    void *rbadr;
    int rbsize;
} DmaEnv;
typedef struct DmaChan {
    volatile int chcr;
    int pad0[3];
    int madr;
    int pad1[3];
    int qwc;
    int pad2[3];
    int tadr;
} DmaChan;
int sceDmaPutEnv(DmaEnv *env);
void memclr(void *p, int n);
extern DmaChan *D_003A2E50[10];
extern int D_004143A0[10];
int sceDmaReset(int mode)
{
    DmaEnv env;
    int old;
    int i;

    old = *((volatile int *)0x1000E000) & 1;
    for (i = 0; i < 10; i++) {
        if (D_004143A0[i] != 0) {
            int *ch = (int *)D_003A2E50[i];
            ch[0x00 / 4] = 0;
            ch[0x30 / 4] = 0;
            ch[0x10 / 4] = 0;
            ch[0x50 / 4] = 0;
            ch[0x40 / 4] = 0;
            ch[0x80 / 4] = 0;
        }
    }
    *((volatile int *)0x1000E010) = 0xFF1F;
    *(int *)((volatile int *)0x1000E010) = *((volatile int *)0x1000E010) & 0xFF1F0000;
    memclr(&env, 0x14);
    sceDmaPutEnv(&env);
    if (mode == 1) {
        *((volatile int *)0x1000E000) = *((volatile int *)0x1000E000) | 1;
    }
    return old;
}
