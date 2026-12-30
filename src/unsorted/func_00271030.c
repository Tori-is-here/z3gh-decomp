#include "m2c_prelude.h"

void func_0026F9A0(void);
void func_0026FAE0(void);
s32 query_render_animation_mask(s32, f32);
u8 *register_tcb(void (*)(), s32, s32, s32, s32, void *);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern s32 D_0040BD70[];
extern f32 D_0042803C;
extern u8 *D_0042838C;
extern f32 D_004960D4[];
extern u8 D_00422A18[];
extern void func_0026D350();
extern void func_002700B0();

extern void cleanup_audio_routes();
void func_00271030(u8 *arg0)
{
    u8 *state = arg0 + 0x30;
    s32 mask;
    s32 audio;
    u8 *tcb;
    void (*callback)();
    mask = -1;
    mask &= query_render_animation_mask(*((s32 *)(*((u8 **)(*((u8 **)(D_0042838C + 0x24)) + 0x1C)) + 8)),
                                        *((s32 *)(D_0042838C + 0x98)) * D_0042803C);
    func_0026F9A0();
    func_0026FAE0();
    if (mask == 0xFF) {
        *((s32 *)(D_0042838C + 0x15C)) = 0;
        *((s32 *)state) = 0;
        *((s32 *)(state + 8)) = 0;
        *((s32 *)(state + 0xC)) = 4;
        tcb = register_tcb(func_0026D350, 0, 0x3100, 0x200, 1, D_00422A18);
        *((s32 *)(tcb + 0x30)) = 0x1e;
        *((s32 *)(D_0042838C + 0x1C0)) = 0;
        tcb = D_0042838C;
        *((s32 *)(tcb + 0x190)) = 0;
        *((s32 *)(tcb + 0x188)) = 0;
        audio = *D_0040BD70;
        cleanup_audio_routes(1);
        set_audio_route_gain(1, *D_004960D4);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, audio | 0x20000, 0);
        if (func_002700B0 == 0)
            callback = 0;
        else
            callback = func_002700B0;
        *((void (**)())(arg0 + 0x1C)) = callback;
    }
}
