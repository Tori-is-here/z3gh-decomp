#include "m2c_prelude.h"

void func_002F0960(void *a, f32 b);
extern f32 D_0042803C;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern void func_002F1580();

void func_002F1610(u8 *arg0)
{
    u8 *s0 = arg0 + 0x30;
    f32 t;
    void *fp;
    func_002F0960(s0, 1.0f);
    if ((*D_0058664E | *D_00586706) & 8) {
        *((f32 *)(s0 + 4)) = D_0042803C;
    }
    t = *((f32 *)(s0 + 4)) - D_0042803C;
    *((f32 *)(s0 + 4)) = t;
    if (t >= 0.0f) {
        return;
    }
    *((f32 *)(s0 + 4)) = 50.0f;
    if (func_002F1580 == 0U) {
        fp = 0;
    } else {
        fp = (void *)func_002F1580;
    }
    *((void **)(arg0 + 0x1C)) = fp;
}
