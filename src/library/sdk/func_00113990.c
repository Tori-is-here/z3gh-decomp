/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceSifRebootIop: from https://github.com/nathanialf/ico-pc (sce/libkernl/iopreset.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int format_deci2_debug_output(const char *fmt, ...);
void sceSifInitRpc(int mode);
void func_0010D9C0(void);
int func_001137C0(char *arg, int mode);
extern char D_00414F30[];
extern char D_00414F20[];
int func_00113990(const char *arg)
{
    char buf[80];
    char *s = D_00414F20;
    char *d;
    char *p;

    for (p = (char *)arg; *p != 0; p++) {
    }

    if ((unsigned int)(p + 11 - (char *)arg) > 80) {
        format_deci2_debug_output(D_00414F30, arg);
        return 0;
    }
    sceSifInitRpc(0);
    func_0010D9C0();
    d = buf;
    while (*s != 0) {
        *d++ = *s++;
    }
    while (*arg != 0) {
        *d++ = *arg++;
    }
    *d = 0;
    return func_001137C0(buf, 0);
}
