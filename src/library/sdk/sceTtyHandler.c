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
/* derived name */
/* the tty socket record sceTtyInit hands DECI2 for sceTtyHandler.  The four
   header words are volatile: the handler writes them from interrupt level
   while sceTtyWrite and sceTtyInit poll them.  The buffer and queue pointers
   below them are plain.  The names are ours. */
typedef struct {       /* field names derived */
    volatile int s;    /* 0x00 the DECI2 socket */
    volatile int wlen; /* 0x04 bytes left to send */
    volatile int rlen; /* 0x08 bytes received into rbuf */
    volatile int busy; /* 0x0C set while a send is outstanding */
    char *wbuf;        /* 0x10 */
    char *rbuf;        /* 0x14 */
    TtyQueue *q;       /* 0x18 the receive queue */
} TtyRec;
extern char D_004149E8[];
extern char D_00414A10[];
extern char D_00414A28[];
extern char D_00414A40[];
void QueuePeekWriteDone(TtyQueue *q);
void sceTtyHandler(int event, int param, void *opt)
{
    TtyRec *tty = opt;
    int n;
    int i;
    char *hdr;

    switch (event) {
    case 1:
    case 2:
        if (param != 0) {
            if (320 < (unsigned int)(tty->rlen + param)) {
                kprintf(D_004149E8);
            }
            i = sceDeci2ExRecv(tty->s, tty->rbuf + tty->rlen, (unsigned short)param);
            if (i < 0) {
                kprintf(D_00414A10);
            }
            tty->rlen = tty->rlen + i;
            return;
        }
        hdr = tty->rbuf;
        for (i = 12; i < *(unsigned short *)hdr; i++) {
            *tty->q->wp = tty->rbuf[i];
            QueuePeekWriteDone(tty->q);
        }
        tty->rlen = 0;
        return;

    case 3:
        n = sceDeci2ExSend(tty->s, tty->wbuf, (unsigned short)tty->wlen);
        if (n < 0) {
            kprintf(D_00414A28, n);
            break;
        }
        tty->wbuf = tty->wbuf + n;
        tty->wlen = tty->wlen - n;
        return;

    case 4:
        if (tty->wlen != 0) {
            kprintf(D_00414A40, tty->wlen);
        }
        break;

    default:
        return;
    }
    tty->busy = 0;
}
