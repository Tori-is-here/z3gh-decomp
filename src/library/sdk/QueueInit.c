/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/ico_tty.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libkernl/tty.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* derived name */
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
/* derived name */
/* tty.o's .bss, in link order: the receive queue QueueInit sets up (a
   16-byte header and a 256-byte ring), the DECI2 socket record, then the send
   and receive packets (320 bytes each, 64-aligned for the DECI2 transfer). */
#define tty_queue D_00429100
extern TtyQueue tty_queue;
void *QueueInit(int size)
{
    tty_queue.size = size;
    tty_queue.count = 0;
    tty_queue.wp = tty_queue.buf;
    tty_queue.rp = tty_queue.buf;
    return &tty_queue;
}
