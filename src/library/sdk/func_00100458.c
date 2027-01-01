/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* checkModelVersion: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003964c0.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern char D_00414180[];
extern int func_0010F5E8(const char *path, int flag);
extern int func_0010FC30(int fd, void *buf, int nbyte);
extern int func_0010F878(int fd);
extern int func_00122138(const char *s);
int func_00100458(void)
{
    char buf[256];
    char *p;
    int fd;
    int i;

    fd = func_0010F5E8(D_00414180, 1);
    if (fd < 0) {
        return -1;
    }
    for (i = 0, p = buf; (unsigned int)i < 256; p++, i++) {
        func_0010FC30(fd, p, 1);
        if (*p == 0) {
            break;
        }
    }
    func_0010F878(fd);
    return func_00122138(&buf[i - 9]) > 0x1315670;
}
