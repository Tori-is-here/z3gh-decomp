#include "common.h"

static __inline__ void store_gp(void **target) { __asm__ volatile("sw $28, %0" : "=m"(*target)); }

s32 disable_interrupts(void);
s32 enable_interrupts(void);

extern void *D_00430980;
extern void *D_00430984;

s32 func_00118B60(s32);

void *func_00118048(void *arg0)
{
    s32 enabled;
    void *old;

    if (func_00118B60(1) != 0)
        return NULL;
    enabled = disable_interrupts();
    old = D_00430980;
    D_00430980 = arg0;
    store_gp(&D_00430984);
    if (enabled != 0)
        enable_interrupts();
    return old;
}
