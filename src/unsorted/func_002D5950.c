#include "m2c_prelude.h"

extern void *D_00576740[];
extern void retire_tcb_record(void *);
void func_002D5950(s32 index)
{
    if (D_00576740[index] != 0)
        retire_tcb_record(D_00576740[index]);
}
