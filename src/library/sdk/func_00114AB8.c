/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* libkernl_install_patches: from https://github.com/new-coke/rez-decomp (src/sce/libkernl_patch.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

void func_00114A60(void *dst, void *src, int size);
void *func_00114AA8(int num);
void func_00114A50(int num, void *func);
void FlushCache_0010A4E0(int mode);
typedef struct SyscallPatch {
    int num;
    void *func;
} SyscallPatch;
extern SyscallPatch D_003A4688[8];
extern char D_003A3F20[];
extern char D_003A4660[];
void func_00114AB8(void)
{
    unsigned int i;
    SyscallPatch *patch;

    if (*(volatile unsigned int *)0x10001810 & 0x100)
        return;
    func_00114A50(D_003A4688[0].num, D_003A4688[0].func);
    func_00114A60((void *)0x80076000, D_003A3F20, 0x740);
    func_00114A60((void *)0x00082000, D_003A4660, 40);
    FlushCache_0010A4E0(0);
    FlushCache_0010A4E0(2);
    func_00114A50(D_003A4688[1].num, D_003A4688[1].func);
    for (i = 2, patch = &D_003A4688[2]; i < 8; i++, patch++)
        func_00114A50(patch->num, func_00114AA8(patch->num));
}
