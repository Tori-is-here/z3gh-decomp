/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00398BB0: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00398bb0.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
extern char D_00415270[];
extern char D_00415298[];
extern void func_00118378(void);
extern int PollSema(int sema);
extern int SignalSema(int sema);
extern void sceSifInitRpc(int mode);
extern volatile int D_003A47A8;
extern int D_003A4780[];
extern int D_003A479C;
extern int D_003A47BC;
extern int D_003A5950[];
extern void format_deci2_debug_output();
extern int func_00118B60(int mode);
extern int sceSifBindRpc(void *cd, unsigned int sid, int mode);
int func_00118970(int cmd)
{
    int i;
    int r;

    func_00118378();
    r = PollSema(D_003A47A8);
    if (D_003A47A8 != r) {
        if (D_003A4780[4] > 0)
            format_deci2_debug_output(D_00415270, cmd, D_003A479C);
        return 0;
    }
    D_003A479C = cmd;
    if (func_00118B60(1)) {
        SignalSema(D_003A47A8);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_003A47BC < 0) {
        while (1) {
            if (sceSifBindRpc(D_003A5950, 0x80000595, 0) < 0) {
                if (D_003A4780[4] > 0)
                    format_deci2_debug_output(D_00415298);
                for (i = 0x100000; i != -1; i--)
                    ;
                continue;
            }
            if (D_003A5950[9] != 0)
                break;
            for (i = 0x100000; i != -1; i--)
                ;
        }
        D_003A47BC = 0;
    }
    return 1;
}
