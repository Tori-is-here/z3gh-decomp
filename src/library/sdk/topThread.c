/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/ico_thread.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libkernl/thread.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

int RotateThreadReadyQueue(int priority);
int WakeupThread(int id);
int SuspendThread(int id);
int WaitSema(int sema);
void kprintf(char *fmt, ...);
typedef struct {
    unsigned char code;
    unsigned char id;
} KernEvent;
typedef struct {
    int ridx;
    int widx;
    KernEvent ent[512];
} KernEventRing;
extern int D_00428CC0;
extern char D_00414990[];
void topThread(void *arg)
{
    KernEventRing *ring = (KernEventRing *)arg;
    int i;

    while (1) {
        WaitSema(D_00428CC0);
        i = ring->ridx & 0x1FF;
        ring->ridx = i + 1;
        switch (ring->ent[i].code) {
        case 0:
            WakeupThread(ring->ent[i].id);
            break;
        case 1:
            RotateThreadReadyQueue(ring->ent[i].id);
            break;
        case 2:
            SuspendThread(ring->ent[i].id);
            break;
        default:
            kprintf(D_00414990);
            break;
        }
    }
}
