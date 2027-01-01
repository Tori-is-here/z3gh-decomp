/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_0010B038.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* libkernl_defer_rotate_queue: from https://github.com/new-coke/rez-decomp (src/sce/libkernl_patch.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct DeferCmd {
    unsigned char type;
    unsigned char arg;
} DeferCmd;
typedef struct DeferQueue {
    int rd;
    int wr;
    DeferCmd cmd[512];
} DeferQueue;
struct DeferQueue;
int iSignalSema(int sema);
extern int D_00428CC0;
extern int D_003A3018;
extern DeferQueue D_00428CC8;
int func_0010B1C0(int prio)
{
    int i;
    DeferQueue *dq;

    if ((unsigned int)prio >= 128 || !D_003A3018)
        return -1;
    dq = &D_00428CC8;
    i = dq->wr & 0x1ff;
    dq->wr = i + 1;
    dq->cmd[i].type = 1;
    dq->cmd[i].arg = prio;
    iSignalSema(D_00428CC0);
    return prio;
}
