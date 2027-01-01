/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceCdDiskReady_old: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003992f0.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
int disable_interrupts(void);
int enable_interrupts(void);
typedef unsigned int u_int;
extern char D_003A4780[];
extern int D_003A47C0;
extern int D_003A47D0;
extern volatile int D_003A47AC;
extern int D_00430BD0[];
extern int D_00430C10[];
extern int D_003A5980[];
extern char D_00415340[];
extern char D_00415358[];
extern char D_00415378[];
extern void format_deci2_debug_output();
extern void func_00118378(void);
extern int PollSema(int sema);
extern int SignalSema(int sema);
extern int func_00118C00(int mode);
extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(void *cd, unsigned int sid, int mode);
extern void sceSifWriteBackDCache(void *p, int size);
int sceSifCallRpc();
int func_00119160(int mode)
{
    int i;
    int r;
    int b;

    if (*(int *)(D_003A4780 + 0x10) > 0)
        format_deci2_debug_output(D_00415340);
    i = disable_interrupts();
    D_003A47C0 = 1;
    if (i)
        enable_interrupts();
    func_00118378();
    r = PollSema(D_003A47AC);
    if (D_003A47AC != r)
        return 6;
    if (func_00118C00(1)) {
        SignalSema(D_003A47AC);
        return (mode != 8) ? 6 : -1;
    }
    do {
        sceSifInitRpc(0);
        b = D_003A47D0;
    } while (0);
    if (b < 0) {
        while (1) {
            if (sceSifBindRpc(D_00430BD0, 0x8000059A, 0) < 0) {
                if (*(int *)(D_003A4780 + 0x10) > 0)
                    format_deci2_debug_output(D_00415358);
                for (i = 0x100000; i != -1; i--)
                    ;
                continue;
            }
            if (D_00430BD0[9] != 0)
                break;
            for (i = 0x100000; i != -1; i--)
                ;
        }
        D_003A47D0 = 0;
    }
    D_00430C10[0] = mode;
    sceSifWriteBackDCache(D_00430C10, 4);
    if (sceSifCallRpc(D_00430BD0, 0, 0, D_00430C10, 4, D_003A5980, 4, 0, 0) < 0) {
        SignalSema(D_003A47AC);
        return (mode != 8) ? 6 : -1;
    }
    if (*(int *)(D_003A4780 + 0x10) > 0)
        format_deci2_debug_output(D_00415378);
    r = *(int *)((u_int)D_003A5980 | 0x20000000);
    SignalSema(D_003A47AC);
    return r;
}
