#include "m2c_prelude.h"

extern s32 D_00428320;
extern void *D_00541C20[30];
extern void retire_tcb_record(void *);
void func_0023E4C0(void)
{
    s32 i;
    s32 j;
    if (D_00428320 != 0) {
        for (i = 0; i < 30; i++) {
            if (D_00541C20[i] != 0) {
                retire_tcb_record(D_00541C20[i]);
                D_00541C20[i] = 0;
            }
        }
    }
    D_00428320 = 1;
    for (j = 0; j < 30; j++)
        D_00541C20[j] = 0;
}
