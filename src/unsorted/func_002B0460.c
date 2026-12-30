#include "m2c_prelude.h"

s32 register_tcb(void *, s32, s32, s32, s32, void *);
extern char D_004261C0[];
extern void *D_00428480;
extern void func_002A86A0();

void func_002B0460(void)
{
    void *temp_s0;
    temp_s0 = D_00428480;
    if (temp_s0 == ((void *)0)) {
        return;
    }
    *((s32 *)(((s8 *)temp_s0) + 0xC)) = (s32)(*((s32 *)(((s8 *)temp_s0) + 0xC)) | 1);
    if (*((s32 *)(((s8 *)temp_s0) + 0x124)) >= 0) {
        *((s32 *)(((s8 *)temp_s0) + 0x128)) = register_tcb(&func_002A86A0, 0, 0x8000, 0x4000, 0, D_004261C0);
        *((s32 *)(((s8 *)temp_s0) + 0x12C)) = 0;
    }
}
