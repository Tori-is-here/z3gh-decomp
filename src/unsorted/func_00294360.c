#include "m2c_prelude.h"

extern s32 D_004283E8, D_00427C58, D_00428434;
extern void *D_0042843C, *D_00428440, *D_0042844C, *D_00428450;
extern s32 D_004283D8, D_004283DC;
extern void retire_tcb_record(void *);
extern void release_pool_block(void *);
void func_00294360(void)
{
    if (D_0042843C != 0)
        retire_tcb_record(D_0042843C);
    if (D_00428440 != 0)
        retire_tcb_record(D_00428440);
    if (D_0042844C != 0)
        release_pool_block(D_0042844C);
    if (D_00428450 != 0)
        release_pool_block(D_00428450);
    D_004283E8 = 0;
    D_00427C58 = -1;
    D_0042843C = 0;
    D_00428440 = 0;
    D_00428434 = 0;
    D_0042844C = 0;
    D_00428450 = 0;
    D_004283D8 = 0;
    D_004283DC = 0;
}
