#include "m2c_prelude.h"

typedef struct Tcb {
    u8 pad[0x30];
    void *owner;
    s32 zero;
    float value;
    void *arg;
} Tcb;
extern void func_001D7900(void);
extern u8 D_00420B00[];
extern Tcb *register_tcb(void (*)(void), s32, s32, s32, u32, void *);
extern void retire_tcb_records_by_masks(s32, u32, s32);

void func_001D9C50(u8 *arg0, void *arg1)
{
    u32 mask;
    Tcb *tcb;
    switch (*(s32 *)(arg0 + 0x1350)) {
    case 0: mask = 0x4000C000; break;
    case 1: mask = 0x40014000; break;
    case 2: mask = 0x40024000; break;
    case 3: mask = 0x40044000; break;
    }
    retire_tcb_records_by_masks(0x20, mask, 1);
    tcb = register_tcb(func_001D7900, 0, 0x5380, 0x20, mask, D_00420B00);
    if (tcb) {
        tcb->owner = arg0;
        tcb->zero = 0;
        tcb->value = 15.0f;
        tcb->arg = arg1;
    }
}
