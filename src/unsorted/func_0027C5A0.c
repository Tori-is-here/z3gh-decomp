#include "m2c_prelude.h"

M2C_UNK func_00271520();
M2C_UNK func_00271570();
M2C_UNK func_0027BF80();
void build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK queue_zbuf_register_update();
M2C_UNK set_audio_route_state();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_004283AC;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern void func_0027EB10();

void func_0027C5A0(u8 *arg0)
{
    u8 *graph;
    u8 *p;
    void *callback;
    s32 temp_a0;
    *((s32 *)(D_004283AC + 0xA0)) += 1;
    *((s32 *)(D_004283AC + 0x100)) += 1;
    *((s32 *)(D_004283AC + 0x130)) += 1;
    *((s32 *)(D_004283AC + 0x190)) += 1;
    *((s32 *)(D_004283AC + 0xD0)) += 1;
    func_0027BF80();
    *((s32 *)(D_004283AC + 0x160)) += 1;
    temp_a0 = *((s32 *)(D_004283AC + 0x2C));
    D_004282F8 = temp_a0;
    D_00428300 = 0x11401400;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x11401400);
    D_00427EB8 = 0;
    queue_zbuf_register_update(0, 1);
    graph = *((u8 **)(D_004283AC + 0x28));
    push_render_state_record(0);
    load_default_render_state_record(0);
    build_and_dispatch_render_records_from_source_graph(
        *((s32 *)(*((s32 *)(graph + 0x14)) + *((s32 *)(D_004283AC + 0x158)) * 4)), 1,
        *((s32 *)(D_004283AC + 0x160)) * D_0042803C);
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    if ((*D_0058664E | *D_00586706) != 0) {
        p = D_004283AC;
        *((s32 *)(p + 0x98)) = 1;
        *((s32 *)(p + 0xA0)) = 0;
        p = D_004283AC;
        *((s32 *)(p + 0xF8)) = 6;
        *((s32 *)(p + 0x100)) = 0;
        p = D_004283AC;
        *((s32 *)(p + 0x128)) = 7;
        *((s32 *)(p + 0x130)) = 0;
        p = D_004283AC;
        *((s32 *)(p + 0xC8)) = 9;
        *((s32 *)(p + 0xD0)) = 0;
        p = D_004283AC;
        *((s32 *)(p + 0xD8)) = -1;
        func_00271520(2, *((s32 *)(p + 0xD8)));
        set_audio_route_state(1, 1);
        func_00271570(0);
        if (func_0027EB10 == 0) {
            callback = 0;
        } else {
            callback = func_0027EB10;
        }
        *((void **)(arg0 + 0x1C)) = callback;
    }
}
