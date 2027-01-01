/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00398EB0: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00398bb0.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
extern void func_00118378(void);
extern int PollSema(int sema);
extern int SignalSema(int sema);
extern void sceSifInitRpc(int mode);
extern char D_004152D0[];
extern char D_004152F8[];
extern int D_003A4780[];
extern void format_deci2_debug_output();
extern int sceSifBindRpc(void *cd, unsigned int sid, int mode);
extern volatile int D_003A47AC;
extern int D_003A4798;
extern int D_003A47D4;
extern int D_003A6300[];
extern int func_00118C00(int mode);
int func_00118C70(int cmd)
{
    int i;
    int r;

    func_00118378();
    r = PollSema(D_003A47AC);
    if (D_003A47AC != r) {
        if (D_003A4780[4] > 0)
            format_deci2_debug_output(D_004152D0, cmd, D_003A4798);
        return 0;
    }
    D_003A4798 = cmd;
    if (func_00118C00(1)) {
        SignalSema(D_003A47AC);
        return 0;
    }
    sceSifInitRpc(0);
    if (D_003A47D4 < 0) {
        while (1) {
            if (sceSifBindRpc(D_003A6300, 0x80000593, 0) < 0) {
                if (D_003A4780[4] > 0)
                    format_deci2_debug_output(D_004152F8);
                for (i = 0x100000; i != -1; i--)
                    ;
                continue;
            }
            if (D_003A6300[9] != 0)
                break;
            for (i = 0x100000; i != -1; i--)
                ;
        }
        D_003A47D4 = 0;
    }
    return 1;
}
