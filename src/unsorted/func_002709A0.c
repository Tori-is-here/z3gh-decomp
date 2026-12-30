#include "m2c_prelude.h"
#include "task_callback.h"

void func_0026F9A0(void);
void func_0026FAE0(void);
void func_0027F0B0(void);
void func_002943F0(s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 query_render_animation_mask(s32, f32);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern s32 D_0040BD7C[];
extern f32 D_0042803C;
extern u8 *D_0042838C;
extern f32 D_004960D4[];
extern void func_002700B0(u8 *);

extern void cleanup_audio_routes(s32);
void func_002709A0(u8 *arg0)
{
    s32 temp_s2;
    u8 *temp_s0;
    u8 *state;
    temp_s0 = arg0 + 0x30;
    func_0026F9A0();
    func_0026FAE0();
    if (query_render_animation_mask(
            *((s32 *)(*((u8 **)(*((u8 **)(D_0042838C + 0x24)) + 0x1C)) + *((s32 *)(D_0042838C + 0x120)) * 4)),
            *((s32 *)(D_0042838C + 0x128)) * D_0042803C) == 0xFF) {
        *((s32 *)(D_0042838C + 0x15C)) = 0;
        *((s32 *)(D_0042838C + 0x1C0)) = 3;
        state = D_0042838C;
        *((s32 *)(state + 0x190)) = -1;
        *((s32 *)(state + 0x188)) = 0;
        temp_s2 = *D_0040BD7C;
        cleanup_audio_routes(1);
        set_audio_route_gain(1, *D_004960D4);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, temp_s2 | 0x20000, 0);
        *((s32 *)temp_s0) = 0;
        *((s32 *)(temp_s0 + 8)) = *((s32 *)(D_0042838C + 0x50));
        *((s32 *)(temp_s0 + 0xC)) = 4;
        func_0027F0B0();
        func_002943F0(6, 0, 0, 0, 0, 0, 0, 0, 0x1F);
        set_task_callback(arg0, func_002700B0);
    }
}
