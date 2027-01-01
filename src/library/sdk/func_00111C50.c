/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

struct iob {
    int fd, flags, x8, xC;
};
struct SemaParam {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
typedef struct {
    int sema;
    long long *res;
    int rsize;
    int fd;
    long long offset;
    int whence;
    int idx;
} SeekArg;
extern int D_003A30BC;
extern int D_003A30CC;
extern int D_003A3038[32];
extern SeekArg D_0042B0C0;
extern struct iob D_0042C5C0[];
extern char D_0042C7C0[];
extern int D_0042BD00[];
extern char D_00414EB0[];
struct iob *get_iob(int);
int _sceFsWaitS(int);
void func_0010EFF0(void);
int CreateSema(struct SemaParam *);
int DeleteSema(int);
int SignalSema(int);
int WaitSema(int);
int func_0010EA50(void *, int, int, void *, int, void *, int, void *, void *, int);
long long func_00111C50(int fd, long long offset, int whence)
{
    struct SemaParam sp;
    long long res;
    struct iob *io;
    SeekArg *arg;
    int sema, r, flags, nowait, i;

    arg = &D_0042B0C0;
    io = get_iob(fd);
    _sceFsWaitS(0x16);
    if (D_003A30BC == 0 || io == 0 || (flags = io->flags) == 0) {
        func_0010EFF0();
        return -9;
    }
    arg->fd = io->fd;
    arg->offset = offset;
    arg->whence = whence;
    arg->idx = io - D_0042C5C0;
    sp.maxCount = 1;
    sp.option = (unsigned int)D_00414EB0;
    sp.initCount = 0;
    sema = CreateSema(&sp);
    arg->res = &res;
    arg->rsize = 8;
    D_0042B0C0.sema = sema;
    if (flags & 0x8000) {
        WaitSema(D_003A30CC);
        r = (int)D_003A3038;
        i = 0;
        do {
            do {
                nowait = flags & 0x8000;
            } while (0);
        } while (0);
        for (; i < 32; i++) {
            if (D_003A3038[i] == -1) {
                D_003A3038[i] = arg->sema;
                arg->sema = -arg->sema;
                break;
            }
        }
        SignalSema(D_003A30CC);
    } else {
        r = (int)D_0042C7C0;
        i = (int)D_0042BD00;
        nowait = 0;
    }
    if (func_0010EA50(D_0042C7C0, 0x16, 0, &D_0042B0C0, 0x20, D_0042BD00, 4, 0, 0, nowait) < 0) {
        DeleteSema(sema);
        func_0010EFF0();
        return -11;
    }
    r = *(int *)((unsigned int)D_0042BD00 | 0x20000000);
    func_0010EFF0();
    if (r == 0) {
        DeleteSema(sema);
        return -11;
    }
    if (nowait) {
        DeleteSema(sema);
        return 0;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return res;
}
