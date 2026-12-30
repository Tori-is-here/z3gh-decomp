#include "m2c_prelude.h"

void func_0020FA70(void *);
void func_00217620(s32, s32);
void memset_00125858(void *, s32, s32);
s32 register_tcb(void *, s32, s32, s32, s32, void *);
void retire_tcb_record(s32);
extern void (*D_004212F4[])(void *);
extern void (*D_004212FC[])(void *);
extern s32 D_00421308[];
extern u8 *D_004279D4;
extern void func_00218C50();

typedef struct { s32 pad0; void *p4; s32 pad8; s32 state; u8 padc[0x10]; s16 a20; s16 a22; s16 a24; } Obj;

void func_00219610(Obj *arg0)
{
    u8 sp30[16];
    s32 t;
    switch (arg0->state) {
    case 1:
        func_00217620(-1, 1);
        func_0020FA70(sp30);
        arg0->p4 = sp30;
        arg0->a22 = 0;
        arg0->a20 = 0xF;
        arg0->a24 = 0;
        D_004212F4[0](arg0);
        t = register_tcb(func_00218C50, 0, 0x5A00, 0x400, 0x40002, D_00421308);
        if (t != 0) {
            memset_00125858((void *)(t + 0x30), 0, 0x10);
            *((s32 *)(D_004279D4 + 0x1A8)) = t;
            *((s32 *)(D_004279D4 + 0x1AC)) = 0x42C80000;
        }
        arg0->a22 = 0;
        arg0->a20 = 0x10;
        arg0->a24 = 0;
        D_004212FC[0](arg0);
        break;

    case 2:
        t = *((s32 *)(D_004279D4 + 0x1A8));
        if (t != 0) {
            retire_tcb_record(t);
            *((s32 *)(D_004279D4 + 0x1A8)) = 0;
        }
        func_00217620(-1, 0x400);
        break;
    }
}
