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
    unsigned int buflen;
    void *buf;
    char name[0x400];
} FsReadlink_X;
extern FsReadlink_X D_0042B0C0;
extern char D_00414EF8[];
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
int func_00112330(const char *name, void *buf, unsigned int buflen)
{
    FsReadlink_X *call = &D_0042B0C0;
    struct SemaParam_X param;
    int result;
    int sema;
    int sent;
    int i;

    _sceFsWaitS(0x11);
    if (D_003A30BC == 0)
        func_0010F0E8();
    i = 0;
    while (i < 0x400) {
        if ((*(((char *)call + i) + 0x14) = name[i]) == 0)
            break;
        i++;
    }
    if (i == 0x400) {
        *((char *)call + 0x413) = 0;
    }
    if (buflen >= 0x400) {
        buflen = 0x3FF;
    }
    call->buf = buf;
    call->buflen = buflen;
    sceSifWriteBackDCache(buf, buflen);
    param.maxCount = 1;
    param.option = (unsigned)D_00414EF8;
    param.initCount = 0;
    sema = CreateSema(&param);
    call->result = &result;
    call->sema = sema;
    call->resultSize = 4;
    if (func_0010EA50(D_0042C7C0, 0x19, 0, &D_0042B0C0, 0x80C, D_0042BD00, 4, 0, 0, 0) < 0) {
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
