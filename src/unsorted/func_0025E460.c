#include "m2c_prelude.h"

void func_002302C0(s32 a0, f32 f12);
void mark_render_active_entry(s32 a0, s32 a1);
void retire_tcb_record(u8 *a0);
void set_resource_translation_context(s32 a0, s32 a1);
extern u8 *D_00427A04;
extern s32 D_00427EB8;
extern u8 *D_00428160;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern f32 D_00428304;
extern u8 *D_00543260[];

void func_0025E460(u8 *arg0)
{
    u8 *s0 = arg0 + 0x30;
    s32 v1;
    u8 **s1;
    u8 *v;
    u8 *a;
    a = D_00427A04;
    if (D_00428160 != 0) {
        v1 = *((s32 *)(D_00428160 + 0x892C));
    } else {
        v1 = 0;
    }
    if (v1 != 0) {
        return;
    }
    {
        s32 t = *((s32 *)(a + 0x1110));
        D_004282F8 = t;
        D_00428300 = 0x04010000;
        D_004282FC = 0;
        set_resource_translation_context(t, 0x04010000);
    }
    D_00427EB8 = 0;
    switch (*((s32 *)(s0 + 4))) {
    case 1:
        func_002302C0(*((s32 *)(s0 + 0x18)), *((f32 *)(s0 + 0xC)));
        break;

    case 0:
        if (*((f32 *)(s0 + 8)) < 11.0f) {
            func_002302C0(*((s32 *)(s0 + 0x18)), 1.0f);
        }
        *((f32 *)(s0 + 8)) = *((f32 *)(s0 + 8)) + D_00428304;
        break;

    case 2:
        if (*((f32 *)(s0 + 8)) < 11.0f) {
            func_002302C0(*((s32 *)(s0 + 0x18)), 1.0f);
        } else {
            s1 = &D_00543260[*((s32 *)(s0 + 0x14))];
            v = *s1;
            if (v != 0) {
                u8 **s2 = (u8 **)(v + 0x30);
                s1 = &D_00543260[*((s32 *)(s0 + 0x14))];
                if (((void *)(*((s32 *)(v + 0x48)))) != 0) {
                    mark_render_active_entry(*((s32 *)(v + 0x48)), 1);
                }
                if (*s2 != 0) {
                    retire_tcb_record(*s2);
                }
                retire_tcb_record(*s1);
                *s1 = 0;
            }
        }
        *((f32 *)(s0 + 8)) = *((f32 *)(s0 + 8)) + D_00428304;
        break;
    }
}
