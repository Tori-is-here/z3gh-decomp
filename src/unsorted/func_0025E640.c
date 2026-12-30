#include "m2c_prelude.h"

s32 func_0021E7B0(s32);
void advance_render_animation_node(s32, f32);
void collect_and_render_records_for_node(s32);
void retire_tcb_record(void *);
void set_resource_translation_context(s32, s32);
extern u8 *D_00427A04;
extern s32 D_00427EB8;
extern u8 *D_00428160;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern f32 D_00428304;

typedef struct { f32 f; s32 n; } S;

static inline s32 battle_held(void) { if (D_00428160 != 0) return *(s32 *) ((u8 *) D_00428160 + 0x892C); return 0; }
static inline s32 battle_mode(void) { if (D_00428160 != 0) return *(s8 *) ((u8 *) D_00428160 + 0x89B5); return 0; }
void func_0025E640(void *arg0)
{
    u8 *s1 = D_00427A04;
    S *s0 = (S *)(((u8 *)arg0) + 0x30);
    s32 a;
    if (func_0021E7B0(0x80000000) != 0 && battle_mode() != 1) {
        if (s0->n != 0)
            collect_and_render_records_for_node(s0->n);
    }
    if (battle_held() == 0) {
        s0->f = s0->f + D_00428304;
        a = *((s32 *)(s1 + 0x10EC));
        D_004282F8 = a;
        D_00428300 = 0x04000000;
        D_004282FC = 0;
        set_resource_translation_context(a, 0x04000000);
        D_00427EB8 = 0;
        advance_render_animation_node(s0->n, 1.0f);
        if (!(s0->f < 80.0f))
            retire_tcb_record(arg0);
    }
}
