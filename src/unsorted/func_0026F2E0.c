#include "m2c_prelude.h"
void func_0026D430(void);
void func_0026D5A0(void);
void func_0027B700(void);
s32 query_render_animation_mask(s32, f32);
void request_audio_resource_on_route(s32, s32, s32);
void set_audio_route_gain(s32, f32);
void set_audio_route_state(s32, s32);
extern s32 D_0040BD98[];
extern f32 D_0042803C;
extern u8 *D_0042838C;
extern f32 D_004960D4[];
extern void func_0026E020(u8 *);

void func_0026F2E0(u8 *arg0)
{
    u8 *state;
    u8 *model;
    s32 mask;
    void (*callback)(u8 *);
    u8 *global;
    state = arg0 + 0x30;
    func_0026D430();
    func_0026D5A0();
    mask = -1;
    model = *((u8 **)(D_0042838C + 0x24));
    mask &=
        query_render_animation_mask(*((s32 *)(*((u8 **)(model + 0x1C)) + *((s32 *)(D_0042838C + 0xF0)) * 4)),
                                    *((s32 *)(D_0042838C + 0xF8)) * D_0042803C);
    mask &=
        query_render_animation_mask(*((s32 *)(*((u8 **)(model + 0x1C)) + *((s32 *)(D_0042838C + 0x210)) * 4)),
                                    *((s32 *)(D_0042838C + 0x218)) * D_0042803C);
    if (mask == 0xFF) {
        global = D_0042838C;
        *((s32 *)(global + 0x15C)) = 0;
        *((s32 *)(global + 0x158)) = 0;
        global = D_0042838C;
        *((s32 *)(global + 0x180)) = 97;
        *((s32 *)(global + 0x18C)) = 0;
        *((s32 *)(global + 0x188)) = 0;
        *((s32 *)(D_0042838C + 0x1C0)) = 10;
        global = D_0042838C;
        *((s32 *)(global + 0x190)) = -1;
        *((s32 *)(global + 0x188)) = 0;
        mask = *D_0040BD98;
        cleanup_audio_routes(1);
        set_audio_route_gain(1, *D_004960D4);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, mask | 0x20000, 0);
        *((s32 *)state) = 0;
        *((s32 *)(state + 8)) = *((s32 *)(D_0042838C + 0x50));
        *((s32 *)(state + 0xC)) = 3;
        func_0027B700();
        if (func_0026E020 == 0)
            callback = 0;
        else
            callback = func_0026E020;
        *((void (**)(u8 *))(arg0 + 0x1C)) = callback;
    }
}
