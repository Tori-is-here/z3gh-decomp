#include "m2c_prelude.h"

void pop_render_state_record();
void set_resource_translation_context(s32, s32);
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 D_005713F0[];
extern void func_002B6620();

s32 func_002B66F0(void *arg0, void *arg1)
{
    s8 *p = *((s8 **)(((s8 *)arg1) + 0x2C));
    s32 idx = *(*((s32 **)arg0));
    s8 *e = ((s8 *)(D_005713F0 + idx * 0xA0)) + *((s32 *)(p + 4)) * 0x28;
    s32 a;
    s32 b;
    s32 c;
    *((f32 *)(((s8 *)arg0) + 0x30)) = 1.0f + *((f32 *)p);
    pop_render_state_record();
    a = *((s32 *)(e + 0x10));
    b = *((s32 *)(e + 0x14));
    c = *((s32 *)(e + 8));
    D_004282F8 = c;
    D_00428300 = b;
    D_004282FC = a;
    set_resource_translation_context(c, b);
    D_00427EB8 = a;
    *((void **)(((s8 *)arg0) + 0x10)) = func_002B6620;
    return 3;
}
