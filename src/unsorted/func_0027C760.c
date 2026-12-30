#include "m2c_prelude.h"
#include "task_callback.h"

s32 func_00271500();
M2C_UNK func_00271520();
M2C_UNK func_0027BF80();
void build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
s32 query_render_animation_mask(s32, f32);
M2C_UNK queue_zbuf_register_update();
M2C_UNK request_audio_resource_on_route();
void set_audio_route_gain(s32, f32);
M2C_UNK set_audio_route_state();
M2C_UNK set_resource_translation_context();
extern s32 D_0040C188[];
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_004283AC;
extern f32 D_004960D4[];
extern void func_0027C5A0();

void func_0027C760(u8 *arg0)
{
    u8 *render;
    u8 *state;
    s32 resource;
    *((s32 *)(D_004283AC + 0xA0)) += 1;
    *((s32 *)(D_004283AC + 0x100)) += 1;
    *((s32 *)(D_004283AC + 0x130)) += 1;
    *((s32 *)(D_004283AC + 0x190)) += 1;
    *((s32 *)(D_004283AC + 0xD0)) += 1;
    func_0027BF80();
    *((s32 *)(D_004283AC + 0x160)) += 1;
    resource = *((s32 *)(D_004283AC + 0x2C));
    D_004282F8 = resource;
    D_00428300 = 0x11401400;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x11401400);
    D_00427EB8 = 0;
    queue_zbuf_register_update(0, 1);
    render = *((u8 **)(D_004283AC + 0x28));
    push_render_state_record(0);
    load_default_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(
        (*((s32 **)(render + 0x14)))[*((s32 *)(D_004283AC + 0x158))], 1,
        *((s32 *)(D_004283AC + 0x160)) * D_0042803C);
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    if (query_render_animation_mask(
            (*((s32 **)(*((u8 **)(D_004283AC + 0x28)) + 0x1C)))[*((s32 *)(D_004283AC + 0xC8))],
            *((s32 *)(D_004283AC + 0xD0)) * D_0042803C) == 0xFF) {
        state = D_004283AC + 0xC8;
        *((s32 *)(state + 0x10)) = (func_00271500() & 0xFF) + 6;
        func_00271520(2, *((s32 *)(state + 0x10)));
        resource = D_0040C188[func_00271500() & 0xFF];
        set_audio_route_gain(1, D_004960D4[0]);
        set_audio_route_state(1, 0);
        request_audio_resource_on_route(1, resource | 0x20000, 0);
        set_task_callback(arg0, func_0027C5A0);
    }
}
