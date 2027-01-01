#include "common.h"

static __inline__ void store_gp(void **target) { __asm__ volatile("sw $28, %0" : "=m"(*target)); }

s32 disable_interrupts(void);
s32 enable_interrupts(void);

extern s32 D_003A47C8;
extern void *D_00430988;
extern void *D_0043098C;
extern s32 D_00430990;

s32 func_001185D8(void);

void *func_00118500(void *arg0, s32 arg1)
{
    s32 enabled;
    void *old;

    if (D_003A47C8 < 0)
        func_001185D8();
    enabled = disable_interrupts();
    old = D_00430988;
    D_00430990 = arg1;
    D_00430988 = arg0;
    store_gp(&D_0043098C);
    if (enabled != 0)
        enable_interrupts();
    return old;
}
