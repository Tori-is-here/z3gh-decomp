#include "m2c_prelude.h"

void retire_tcb_record(void *);
extern u8 *D_00428160;

typedef struct T T; struct T { s32 n; f32 lim; void (*fn)(u8 *); };

void func_001CC160(u8 *arg0, u8 *arg1)
{
    u8 *g = D_00428160;
    T *t = (T *)(arg0 + 0x30);
    if (*((s32 *)(g + 0x1892C - 0x10000)) != 0) {
        return;
    }
    t->n++;
    if (!(t->n * *((f32 *)(g + 0x8930)) < t->lim)) {
        t->fn(arg0);
        retire_tcb_record(arg0);
    }
}
