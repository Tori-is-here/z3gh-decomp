/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceCdLayerSearchFile: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/00398890.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
typedef struct {
    unsigned int lsn;
    unsigned int size;
    char name[0x1C];
} sceCdlFILE;
typedef struct {
    char b[0x24];
} fileblk;
struct sfdata {
    unsigned char file[0x24];
    char name[0x100];
    void *addr;
    int layer;
};
extern volatile int D_003A47A8;
extern char D_003A4780[];
extern int D_003A479C;
extern int D_003A47CC;
extern struct sfdata D_00430A00;
extern char D_00430A24[];
extern int D_00430B40[];
extern int D_00430B80[];
extern char D_00415200[];
extern char D_00415220[];
extern char D_00415238[];
extern char D_00415248[];
extern char D_00415258[];
extern void func_00118378(void);
extern int PollSema(int sema);
extern int SignalSema(int sema);
extern void sceSifInitRpc(int mode);
extern void format_deci2_debug_output();
extern int func_00118B60(int mode);
extern int sceSifBindRpc(void *cd, unsigned int sid, int mode);
extern void sceSifWriteBackDCache(void *p, int size);
int sceSifCallRpc();
int func_00118650(sceCdlFILE *fp, const char *name, int layer)
{
    int i;
    int n;
    int r;
    int b;

    func_00118378();
    r = PollSema(D_003A47A8);
    if (D_003A47A8 != r)
        return 0;
    D_003A479C = 1;
    if (func_00118B60(1)) {
        SignalSema(D_003A47A8);
        return 0;
    }
    do {
        sceSifInitRpc(0);
        b = D_003A47CC;
    } while (0);
    if (b < 0) {
        while (1) {
            if (sceSifBindRpc(D_00430B80, 0x80000597, 0) < 0) {
                if (*(int *)(D_003A4780 + 0x10) > 0)
                    format_deci2_debug_output(D_00415200);
                for (i = 0x100000; i != -1; i--)
                    ;
                continue;
            }
            if (D_00430B80[9] != 0)
                break;
            for (i = 0x100000; i != -1; i--)
                ;
        }
        D_003A47CC = 0;
    }
    for (n = 0; n < 0x100; n++) {
        if ((D_00430A00.name[n] = name[n]) == 0)
            break;
    }
    if (n == 0x100)
        D_00430A00.name[0xFF] = 0;
    if (*(int *)(D_003A4780 + 0x10) > 0)
        format_deci2_debug_output(D_00415220, D_00430A24);
    D_00430A00.layer = layer;
    D_00430A00.addr = &D_00430A00;
    sceSifWriteBackDCache(&D_00430A00, 0x12C);
    if (sceSifCallRpc(D_00430B80, 0, 0, &D_00430A00, 0x12C, D_00430B40, 4, 0, 0) < 0) {
        SignalSema(D_003A47A8);
        return 0;
    }
    *(fileblk *)fp = *(fileblk *)(((unsigned int)&D_00430A00) | 0x20000000);
    if (*(int *)(D_003A4780 + 0x10) > 0)
        format_deci2_debug_output(D_00415238, fp->name);
    if (*(int *)(D_003A4780 + 0x10) > 0)
        format_deci2_debug_output(D_00415248, fp->size);
    if (*(int *)(D_003A4780 + 0x10) > 0)
        format_deci2_debug_output(D_00415258, fp->lsn);
    r = *(int *)(((unsigned int)D_00430B40) | 0x20000000);
    SignalSema(D_003A47A8);
    return r;
}
