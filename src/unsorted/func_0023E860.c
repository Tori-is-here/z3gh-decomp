#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
typedef struct Source {
    u8 unknown_00[0x14];
    void **nodes;
    u32 unknown_18;
    void **records;
} Source;
typedef struct Panel {
    f32 position[4];
    u8 unknown_10[0x20];
    void *nodes[8];
    void *records[6];
    u8 unknown_68[8];
} Panel;
extern u8 *D_00427A04;
extern u8 D_00541CE0[][0x70];
extern s32 func_0021EC40(u32);
extern void func_00243250(s32, void *, s32, s32);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void *build_render_node_from_source(void *, f32);
extern void *acquire_render_record_buffer(void *, f32);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
void func_0023E860(u32 slot)
{
    u8 *textures = *(u8 **)(D_00427A04 + 0x10F0);
    f32 position[8];
    Source *source = *(Source **)(D_00427A04 + 0x10F8);
    Panel *panel = (Panel *)(D_00541CE0[slot] + 0x3A0);
    s32 color = func_0021EC40(slot);
    s32 j;
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = 0x4001000;
    set_resource_translation_context(textures, 0x4001000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    push_render_state_record(0);
    for (j = 0; j < 8; j++) {
        s32 number = slot & 1 ? 8 : 0;
        panel->nodes[j] = build_render_node_from_source(source->nodes[number + j], 0.0f);
    }

    for (j = 0; j < 6; j++) {
        panel->records[j] = acquire_render_record_buffer(source->records[slot & 1 ? 18 : 16], 0.0f);
    }

    sample_render_track_c_from_segment_chain(0.0f, source->records[slot + 0x2F], position, -1);
    vu_copy(panel->position, position);
    pop_render_state_record();
    func_00243250(slot, panel, color, 1);
}
