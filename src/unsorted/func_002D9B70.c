#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Archive { u8 unknown_00[0x14]; void **sources; u8 unknown_18[4]; void **tracks; } Archive;
typedef struct Panel {
    Archive *archive;
    u8 *textures;
    void *model;
    u8 unknown_0C[0x10];
    void *cursors[3];
    void *nodes[2];
    u8 unknown_30[0x10];
    s32 unknown_40;
    s32 number;
    u8 unknown_48[4];
    s8 state;
    u8 unknown_4D;
    u8 variant;
    u8 unknown_4F;
    f32 delay;
    s32 route;
} Panel;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C, D_004960D4[];
extern void set_resource_translation_context(u8 *, s32);
extern void func_002D8FA0(Panel *);
extern void flush_render_queue_records(void);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
extern void func_002C8490(void *, void *);
extern u32 advance_pseudorandom_state(s32);
extern void func_002C84A0(void *, s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern void *acquire_render_record_node(void *, f32);
extern void *build_render_node_from_source(void *, f32);
extern void func_002D9AC0();
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
static inline void play_voice(Panel *panel, s32 number)
{
    s32 voices[3] = {0x1096, 0x1097, 0x1098};

    panel->number = number;
    panel->unknown_40 = 0;
    panel->route = request_audio_resource_on_route(1, voices[number] | 0x20000, 0);
    set_audio_route_gain(panel->route, D_004960D4[0]);
    set_audio_route_state(panel->route, 1);
    panel->delay = 10.0f;
    panel->state = 3;
}
static inline void open_nodes(Panel *panel)
{
    s32 i;

    use_textures(panel->textures, 0x1000);
    for (i = 0; i < 3; i++)
        panel->cursors[i] = acquire_render_record_node(panel->archive->tracks[i + 30], 0.0f);
    panel->nodes[0] = build_render_node_from_source(panel->archive->sources[6], 0.0f);
    panel->nodes[1] = build_render_node_from_source(panel->archive->sources[8], 0.0f);
}
void func_002D9B70(u8 *task)
{
    Panel *panel = *(Panel **)(task + 0x30);
    f32 position[8];
    u32 number;

    use_textures(panel->textures, 0x1000);
    func_002D8FA0(panel);
    flush_render_queue_records();
    panel->delay -= D_0042803C;
    if (panel->delay <= 0.0f) {
        sample_render_track_c_from_segment_chain(0.0f, panel->archive->tracks[19], position, -1);
        func_002C8490(panel->model, position);
        number = advance_pseudorandom_state(0x20) % 3;
        panel->variant = number;
        func_002C84A0(panel->model, panel->variant);
        play_voice(panel, number);
        open_nodes(panel);
        set_task_callback(task, func_002D9AC0);
    }
}
