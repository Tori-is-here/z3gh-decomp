/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    unsigned char reserved_00[0x24];
    int serve;
} McClient_X;
typedef struct {
    int port;
    int slot;
    int flags;
    int maxent;
    void *table;
    char path[1024];
} McPathCommand_X;
extern McClient_X D_00430C40;
extern int D_003A634C;
extern int D_003A6348;
extern McPathCommand_X D_00430CF0;
extern char D_00431200[];
extern int D_00432200[];
int PollSema(int);
int SignalSema(int);
char *strncpy_00128990(char *, const char *, unsigned int);
void sceSifWriteBackDCache(void *, int);
void func_0011AAB8(void *);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
int func_0011AB48(int port, int slot, char *name, void *arg)
{
    int result;

    if (D_00430C40.serve == 0)
        return -0x64;
    if (PollSema(D_003A634C) < 0)
        return -0xC8;
    if (name == 0 || *name == 0) {
        SignalSema(D_003A634C);
        return -0xD2;
    }
    D_00430CF0.port = port;
    D_00430CF0.slot = slot;
    D_00430CF0.table = D_00431200;
    strncpy_00128990(D_00430CF0.path, name, 1023);
    D_00430CF0.path[1023] = 0;
    sceSifWriteBackDCache(D_00431200, 0x400);
    result = sceSifCallRpc(&D_00430C40, 0xC, 1, &D_00430CF0, 0x414, D_00432200, 4, func_0011AAB8, arg);
    if (result != 0) {
        SignalSema(D_003A634C);
        return -0x5B;
    }
    D_003A6348 = 0xC;
    return 0;
}
