#include "m2c_prelude.h"

u8 *func_00217720(s32, s32);
s32 create_ordered_resource_record_with_children(s32, s32, s32);
void memset_00125858(void *, s32, s32);
extern s32 *D_004279D4;
extern void func_00214B00();
extern void func_002182D0();

void func_002187B0(u8 *arg0)
{
    u8 *v;
    s32 idx;
    u8 *s0;
    s32 a;
    v = func_00217720(0, 0x400);
    idx = *((s16 *)(arg0 + 0x20));
    if (v == 0) {
        return;
    }
    *((void **)(v + 8)) = func_002182D0;
    *((void **)(v + 0xC)) = func_00214B00;
    *((float *)(v + 0x18)) = 700.0f;
    s0 = v + 0x20;
    memset_00125858(s0, 0, 0x50);
    a = D_004279D4[idx];
    if (((void *)a) != 0) {
        *((s32 *)(v + 0x10)) = create_ordered_resource_record_with_children(a, 0x04000040, 0);
    }
    if (*((s32 *)(v + 0x10)) != 0) {
        *((s32 *)(s0 + 0x20)) = D_004279D4[*((s16 *)(arg0 + 0x22))];
        *((s32 *)(s0 + 0x28)) = (*((s16 *)(arg0 + 0x22)) << 5) + 0x03001000;
    }
}
