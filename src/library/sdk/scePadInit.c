/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libpad/kfiv_libpad.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libpad/libpad.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

typedef void (*sceSifEndFunc)(void *param);
typedef struct sceSifRpcClientData {
    void *pkt;
    int pid;
    int sema;
    unsigned int mode;
    unsigned int command;
    unsigned int buff;
    unsigned int cbuff;
    sceSifEndFunc endFunc;
    void *endParam;
    unsigned int serve;
} sceSifRpcClientData;
int sceSifBindRpc(struct sceSifRpcClientData *cd, unsigned int sid, int mode);
int scePadGetModVersion(void);
int scePadInit2(int a0);
void format_deci2_debug_output(char *fmt, ...);
extern int D_003A4700;
extern int D_003A4704;
extern sceSifRpcClientData D_004305C0[2];
extern char D_00415020[];
extern char D_00415048[];
int scePadInit(int a0)
{
    int ver;
    int major;
    int i;

    D_003A4700 = 1;
    while (1) {
        sceSifBindRpc(&D_004305C0[0], 0x80000100, 0);
        if (D_004305C0[0].serve != 0) {
            break;
        }
        for (i = 0x10000; i != -1; i--) {
        }
    }
    while (1) {
        sceSifBindRpc(&D_004305C0[1], 0x80000101, 0);
        if (D_004305C0[1].serve != 0) {
            break;
        }
        for (i = 0x10000; i != -1; i--) {
        }
    }
    ver = scePadGetModVersion();
    major = ver >> 8;
    if (major != 4) {
        if (D_003A4704 != 0) {
            format_deci2_debug_output(D_00415020);
            format_deci2_debug_output(D_00415048, 4, 0, major, ver & 0xFF);
        }
        return 0;
    }
    return scePadInit2(a0);
}
