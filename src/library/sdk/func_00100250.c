/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceGsResetGraph_108110: from https://github.com/Dorgengoa/RGDecomp (src/main/sdk/sceGsResetGraph_108110.c, CC0-1.0); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct {
    short interlace, mode, field;
    unsigned short version;
    int active;
    int handler;
} GsState;
extern GsState *sceGsGetGParam(void);
extern u64 GsPutIMR(u64);
extern void func_0010AD40(int);
extern void RemoveIntcHandler(int, int);
extern void SetGsCrt(int, int, int);
void func_00100250(short reset, short interlace, short mode, short field)
{
    GsState *p;
    switch (reset) {
    case 0:
        p = sceGsGetGParam();
        *(volatile u64 *)0x12001000 = 0x200;
        p->interlace = interlace;
        p->mode = mode;
        p->version = (*(volatile u64 *)0x12001000 >> 16) & 255;
        GsPutIMR(0xff00);
        p->field = field != 0;
        if (p->active) {
            func_0010AD40(2);
            RemoveIntcHandler(2, p->handler);
            p->active = 0;
            p->handler = 0;
        }
        SetGsCrt(interlace & 1, mode & 255, field & 1);
        break;
    case 1:
        *(volatile u64 *)0x12001000 = 0x100;
        break;
    case 5:
        p = sceGsGetGParam();
        p->interlace = interlace;
        p->mode = mode;
        p->field = field != 0;
        p->version = (*(volatile u64 *)0x12001000 >> 16) & 255;
        SetGsCrt(interlace & 1, mode & 255, field & 1);
        break;
    }
}
