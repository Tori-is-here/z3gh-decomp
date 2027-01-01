/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/ico_tty.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libkernl/tty.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

/* the receive queue: a 16-byte header (the ring's size, the bytes queued,
   the read and write pointers) and the ring */
typedef struct { /* field names derived */
    int size;
    int count;
    char *rp;
    char *wp;
    char buf[256];
} TtyQueue;
void QueuePeekWriteDone(TtyQueue *q)
{
    int count = q->count + 1;
    char *wp = q->wp + 1;
    int cap = q->size;
    q->count = count;
    cap += 0x10;
    {
        char *end = (char *)q + cap;
        q->wp = wp;
        if (wp == end) {
            q->wp = q->buf;
        }
    }
}
