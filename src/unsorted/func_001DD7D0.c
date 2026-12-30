#include "m2c_prelude.h"

u32 advance_pseudorandom_state();
extern void *D_00428160;

void func_001DD7D0(void *arg0)
{
    s8 *p = arg0;
    void ***a;
    f32 t;
    if (*(p + 0x2000) == 0)
        return;
    a = *((void ****)(p + 0xB88));
    if (a == 0 || *((s16 *)(((s8 *)(*((void **)(p + 0xB8C)))) + 0x26)) < 0 ||
        *((s32 *)(((s8 *)(*(*a))) + 0x20)) <= 1)
        return;
    t = *((f32 *)(p + 0x18DC)) + *((f32 *)(p + 0xC9C)) * *((f32 *)(((s8 *)D_00428160) + 0x8930));
    *((f32 *)(p + 0x18DC)) = t;
    if (!(t <= 10.0f)) {
        *((f32 *)(p + 0x18DC)) = -((f32)(advance_pseudorandom_state(0x20) % 300U));
    }
    *((s32 *)(p + 0x18E0)) = *((f32 *)(p + 0x18DC)) > 0.0f;
}
