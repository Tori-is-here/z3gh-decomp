/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceCdDiskReady: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00399508.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
int disable_interrupts(void);
int enable_interrupts(void);
typedef unsigned int u_int;
extern char D_003A4780[];
extern int D_003A47C0;
extern int D_003A47D0;
extern volatile int D_003A47B0;
extern int D_00430BD0[];
extern int D_00430C10[];
extern int D_003A6200[];
extern char D_00415358[];
extern char D_00415378[];
extern char D_00415390[];
extern void format_deci2_debug_output();
extern void func_00118378(void);
extern int PollSema(int sema);
extern int SignalSema(int sema);
extern void sceSifInitRpc(int mode);
extern int func_00119160(int mode);
extern int sceSifBindRpc(void *cd, unsigned int sid, int mode);
extern void sceSifWriteBackDCache(void *p, int size);
int sceSifCallRpc();
int func_00119378(int mode)
{
    int i;
    int n;
    int r;
    int m;

    if (*(int *)(D_003A4780 + 0x10) > 0)
        format_deci2_debug_output(D_00415390);
    func_00118378();
    r = PollSema(D_003A47B0);
    if (D_003A47B0 != r)
        return (mode != 8) ? 6 : -1;
    sceSifInitRpc(0);
    n = 0;
    if (D_003A47D0 < 0) {
        D_003A47D0++;
        D_003A47D0--;
        while (1) {
            if (sceSifBindRpc(D_00430BD0, 0x8000059C, 0) < 0) {
                if (*(int *)(D_003A4780 + 0x10) > 0)
                    format_deci2_debug_output(D_00415358);
                for (i = 0x100000; i != -1; i--)
                    ;
                continue;
            }
            if (D_00430BD0[9] != 0)
                break;
            if (n >= 0x11) {
                SignalSema(D_003A47B0);
                return func_00119160(mode);
            }
            m = n + 1;
            for (i = 0x100000; i != -1; i--)
                ;
            n = m;
        }
        D_003A47D0 = 0;
    }
    i = disable_interrupts();
    D_003A47C0 = 0;
    if (i)
        enable_interrupts();
    D_00430C10[0] = mode;
    sceSifWriteBackDCache(D_00430C10, 4);
    if (sceSifCallRpc(D_00430BD0, 0, 0, D_00430C10, 4, D_003A6200, 4, 0, 0) < 0) {
        SignalSema(D_003A47B0);
        return (mode != 8) ? 6 : -1;
    }
    if (*(int *)(D_003A4780 + 0x10) > 0)
        format_deci2_debug_output(D_00415378);
    r = *(int *)((u_int)D_003A6200 | 0x20000000);
    SignalSema(D_003A47B0);
    return r;
}
