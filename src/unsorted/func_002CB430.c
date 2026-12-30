#include "m2c_prelude.h"

void func_00134600(s32, s32);
void func_002C84A0(s32, s32);
void func_002C89D0(u8 *);
void advance_render_animation_node(s32, f32);
void collect_render_queue_records(s32);
void flush_render_queue_records(void);
s32 request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern f32 D_004960D4[];
extern void func_002CADC0();

extern void func_002C87D0();
void func_002CB430(u8 *arg0)
{
    u8 *s0 = *((u8 **)(arg0 + 0x30));
    s32 s2;
    f32 f;
    s32 t;
    func_002C87D0(s0, 0);
    t = *((s32 *)(s0 + 4));
    D_004282F8 = t;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(t, 0x2000);
    D_00427EB8 = 0;
    t = *((s32 *)(s0 + 4));
    D_004282F8 = t;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(t, 0x2000);
    D_00427EB8 = 0;
    s2 = *((s32 *)(s0 + 8));
    if (s2 != 0) {
        advance_render_animation_node(s2, 1.0f);
        collect_render_queue_records(s2);
    }
    func_002C89D0(s0);
    flush_render_queue_records();
    func_00134600(0, 0);
    f = *((f32 *)(s0 + 0xD8)) - D_0042803C;
    *((f32 *)(s0 + 0xD8)) = f;
    if (f <= 0.0f) {
        *((s32 *)(s0 + 0xb8)) = 4;
        *((f32 *)(s0 + 0xB4)) = 0.0f;
        *((s32 *)(s0 + 0xDC)) = request_audio_resource_on_route(1, 0x211A5, 0);
        set_audio_route_gain(*((s32 *)(s0 + 0xDC)), D_004960D4[0]);
        set_audio_route_state(*((s32 *)(s0 + 0xDC)), 1);
        *(s0 + 0xbc) = 0;
        *((f32 *)(s0 + 0xB0)) = 5.0f;
        func_002C84A0(*((s32 *)(s0 + 0x9C)), 4);
        *(s0 + 0xC4) = 6;
        *((void **)(arg0 + 0x1C)) = (func_002CADC0 == 0) ? (0) : (func_002CADC0);
    }
}
