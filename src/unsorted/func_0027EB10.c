#include "m2c_prelude.h"

s32 func_00271500();
void func_00271910();
void func_0027BF80();
s32 query_render_animation_mask(s32 a, f32 b);
void request_audio_resource_on_route(s32 a, s32 b, s32 c);
void set_audio_route_gain(s32 a, f32 b);
void set_audio_route_state(s32 a, s32 b);
extern f32 D_0042803C;
extern u8 *D_004283AC;
extern f32 D_004960D4[];
extern void func_0027EA50();

void func_0027EB10(u8 *arg0)
{
    u8 *s1;
    s32 s0;
    void (*callback)();
    s1 = arg0 + 0x30;
    s0 = -1;
    s0 &= query_render_animation_mask(*((s32 *)(*((u8 **)(*((u8 **)(D_004283AC + 0x28)) + 0x1C)) + 4)),
                                      *((s32 *)(D_004283AC + 0xA0)) * D_0042803C);
    *((s32 *)(D_004283AC + 0xA0)) = *((s32 *)(D_004283AC + 0xA0)) + 1;
    *((s32 *)(D_004283AC + 0x100)) = *((s32 *)(D_004283AC + 0x100)) + 1;
    *((s32 *)(D_004283AC + 0x130)) = *((s32 *)(D_004283AC + 0x130)) + 1;
    *((s32 *)(D_004283AC + 0x190)) = *((s32 *)(D_004283AC + 0x190)) + 1;
    *((s32 *)(D_004283AC + 0xD0)) = *((s32 *)(D_004283AC + 0xD0)) + 1;
    func_0027BF80();
    if (s0 != 0xFF) {
        return;
    }
    if (func_00271500()) {
        *((s32 *)s1) = 0;
        if (&func_0027EA50 == 0) {
            callback = 0;
        } else {
            callback = &func_0027EA50;
        }
        *((void (**)())(arg0 + 0x1C)) = callback;
        set_audio_route_gain(1, *D_004960D4);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, 0x210E0, 0);
    } else {
        func_00271910();
        *((s32 *)(arg0 + 0x1C)) = 0;
    }
}
