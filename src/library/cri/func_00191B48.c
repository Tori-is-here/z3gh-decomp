/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern char *volatile D_00446290;
extern int D_003DEB04;
extern char D_0041EAB0[];
void func_00191F98(int size);
int func_00191BB0(void *prm);
void func_00191FC8(void);
void func_00192000(void);
int func_00191B48(void *prm)
{
    int ret;

    D_00446290 = D_0041EAB0;
    D_003DEB04 = 0x32B8;
    do {
    } while (0);
    func_00191F98(D_003DEB04);
    ret = func_00191BB0(prm);
    if (ret != 0) {
        return ret;
    }
    func_00191FC8();
    func_00192000();
    return 0;
}
