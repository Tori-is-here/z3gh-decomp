/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

struct SemaParam_X {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
};
typedef struct {
    int sema;
    int *result;
    int resultSize;
    char name[0x400];
    unsigned char arg[0x400];
    int cmd;
    unsigned int arglen;
    void *buf;
    unsigned int buflen;
} FsDevctl_X;
typedef struct {
    int f0;
    int f4;
    void *f8;
    int fC;
} DevArg_X;
extern FsDevctl_X D_0042B0C0;
extern char D_00414EC8[];
extern int D_003A30BC;
extern int D_0042C7C0[];
extern int D_0042BD00[];
int _sceFsWaitS(int);
void func_0010F0E8(void);
int func_0010EFF0(void);
int CreateSema(struct SemaParam_X *);
int DeleteSema(int);
int WaitSema(int);
void sceSifWriteBackDCache(void *, int);
int func_0010EA50(void *, int, int, void *, int, void *, int, void *, void *, void *);
int func_00111E90(const char *name, int cmd, const void *arg, unsigned int arglen, void *buf,
                  unsigned int buflen)
{
    FsDevctl_X *call = &D_0042B0C0;
    struct SemaParam_X param;
    int result;
    int sema;
    int sent;
    int fno;
    int i;

    _sceFsWaitS(0x17);
    if (D_003A30BC == 0)
        func_0010F0E8();
    i = 0;
    while (i < 0x400) {
        if ((*(((char *)call + i) + 0xC) = name[i]) == 0)
            break;
        i++;
    }
    if (i == 0x400) {
        *((char *)call + 0x40B) = 0;
    }
    if (arglen > 0x400 || buflen > 0x400) {
        goto einval;
    }
    if (cmd == 0x4601) {
        if (((DevArg_X *)arg)->f4 == 0) {
            func_0010EFF0();
            return 0;
        }
        if (((DevArg_X *)arg)->fC == 0) {
        einval:
            func_0010EFF0();
            return -22;
        }
    }
    for (i = 0; i < arglen; i++) {
        call->arg[i] = ((const unsigned char *)arg)[i];
    }
    call->arglen = arglen;
    call->cmd = cmd;
    param.maxCount = 1;
    param.option = (unsigned)D_00414EC8;
    param.initCount = 0;
    sema = CreateSema(&param);
    call->buflen = buflen;
    call->result = &result;
    call->resultSize = 4;
    call->buf = buf;
    call->sema = sema;
    if (cmd == 0x4601) {
        sceSifWriteBackDCache(((DevArg_X *)arg)->f8, ((DevArg_X *)arg)->f4 * ((DevArg_X *)arg)->fC);
        fno = 0x1C;
    } else {
        fno = 0x17;
    }
    sceSifWriteBackDCache(&D_0042B0C0, 0x81C);
    if (func_0010EA50(D_0042C7C0, fno, 0, &D_0042B0C0, 0x81C, D_0042BD00, 4, 0, 0, 0) < 0) {
        DeleteSema(sema);
        func_0010EFF0();
        return -11;
    }
    sent = *(int *)((unsigned)D_0042BD00 | 0x20000000);
    func_0010EFF0();
    if (sent == 0) {
        DeleteSema(sema);
        return -11;
    }
    WaitSema(sema);
    DeleteSema(sema);
    return result;
}
