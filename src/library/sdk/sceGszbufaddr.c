/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph/ico_graph005.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libgraph/graph005.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* derived name */
#include "common.h"

/* libgraph.h's sceGsGParam as this member reads it: the modes unsigned
   (lhu), and the INTC pair as one doubleword, whose 8-byte alignment the
   member's code shows. */
typedef struct {             /* field names derived */
    unsigned short inter;    /* 0x0 */
    unsigned short omode;    /* 0x2 */
    unsigned short ffmd;     /* 0x4 */
    unsigned short version;  /* 0x6 */
    unsigned long long intc; /* 0x8, intcUsed and handler */
} GParam;
short sceGszbufaddr(short psm, short width, short height)
{
    GParam *gp;
    int h;
    int w;

    gp = (GParam *)sceGsGetGParam();
    h = (width + 0x3F) / 0x40;
    if (psm & 2)
        w = (height + 0x3F) / 0x40;
    else
        w = (height + 0x1F) / 0x20;
    if (gp->inter == 1 && gp->ffmd == 0)
        return h * w;
    return h * w * 2;
}
