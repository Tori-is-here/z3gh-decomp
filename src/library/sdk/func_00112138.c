/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

struct SemaParam_5D8 {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
struct FsCall_5D8 {
    int sema;
    int *result;
    int result_size;
    char from[0x400];
    char to[0x400];
};
extern struct FsCall_5D8 D_0042B0C0;
extern int D_003A30BC;
extern int D_0042C7C0[];
extern int D_0042BD00[];
extern char D_00414EE0[];
int _sceFsWaitS(int);
void func_0010F0E8(void);
int func_0010EFF0(void);
int CreateSema(struct SemaParam_5D8 *);
int DeleteSema(int);
int WaitSema(int);
int func_0010EA50(void *, int, int, void *, int, void *, int, void *, void *, void *);
int func_00112138(const char *from, const char *to)
{
    struct FsCall_5D8 *call = &D_0042B0C0;
    struct SemaParam_5D8 sp;
    int sema;
    int result;
    int status;
    int i;

    _sceFsWaitS(0x11);
    if (D_003A30BC == 0)
        func_0010F0E8();
    i = 0;
    while (i < 0x400) {
        if ((*(((char *)call + i) + 0xC) = from[i]) == 0)
            break;
        i++;
    }
    if (i == 0x400) {
        *((char *)call + 0x40B) = 0;
    }
    for (i = 0; i < 0x400; i++) {
        if ((call->to[i] = to[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        call->to[0x3FF] = 0;
    }
    sp.maxCount = 1;
    sp.option = (unsigned)D_00414EE0;
    sp.initCount = 0;
    sema = CreateSema(&sp);
    call->result = &result;
    call->sema = sema;
    call->result_size = 4;
    if (func_0010EA50(D_0042C7C0, 0x18, 0, &D_0042B0C0, 0x80C, D_0042BD00, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        func_0010EFF0();
        return -11;
    }
    status = *(int *)((unsigned)D_0042BD00 | 0x20000000);
    func_0010EFF0();
    if (status == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
