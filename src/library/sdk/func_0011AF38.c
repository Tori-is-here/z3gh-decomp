/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    unsigned char reserved_00[0x24];
    int serve;
} McClient_X;
typedef struct {
    char bytes[0x40];
} McTblGetDir_X;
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
extern McTblGetDir_X D_00430C80;
extern int D_00432200[];
int PollSema(int);
int SignalSema(int);
char *strncpy_00128990(char *, const char *, unsigned int);
void FlushCache_0010A4E0(int);
void func_00119E88(void *);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
int func_0011AF38(int port, int slot, char *name, McTblGetDir_X *info, unsigned int flags)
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
    flags &= 7;
    D_00430CF0.flags = flags;
    D_00430C80 = *info;
    D_00430CF0.table = &D_00430C80;
    strncpy_00128990(D_00430CF0.path, name, 1023);
    D_00430CF0.path[1023] = 0;
    FlushCache_0010A4E0(0);
    result = sceSifCallRpc(&D_00430C40, 0xE, 1, &D_00430CF0, 0x414, D_00432200, 4, func_00119E88, 0);
    if (result != 0) {
        SignalSema(D_003A634C);
        return -0x5B;
    }
    D_003A6348 = 0xE;
    return 0;
}
