#include "m2c_prelude.h"
typedef struct Vec { f32 x, y, z, w; } Vec;
typedef struct Sample { Vec value; f32 unknown_10[4]; } Sample;
typedef struct State { Vec position; Vec color; u8 unknown_20[0x10]; Vec scale; u8 unknown_40[0x10]; } State;
typedef struct Node { u8 unknown_00[0x10]; f32 time; } Node;
typedef struct Key { s32 time; s32 unknown_04[3]; } Key;
typedef struct Track { u8 unknown_00[0x18]; Key *keys; } Track;
typedef struct Source { u8 unknown_00[0x14]; void **nodes; u32 unknown_18; void **tracks; } Source;
typedef struct Panel { Source *source; u8 *textures; u8 unknown_08[8]; Node *node; u8 unknown_14[0x1C]; Track *track; Node *cursor; f32 value; f32 time; s32 key; s8 is_running; u8 unknown_45[3]; u16 flags; } Panel;
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern s32 func_00230260(void *);
extern void collect_render_node_graph(void *, s32);
extern void *build_render_node_from_source(void *, f32);
extern void *acquire_render_record_node(void *, f32);
extern void load_default_render_state_record(State *);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void update_render_state_record(State *);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, void *, s32);
extern s32 sample_short_time_track_value(f32, void *, s32);
extern void set_render_record_value(void *, s32, f32);
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
void func_00268950(Panel *panel)
{
    Node *node = panel->node;
    Node *cursor;
    State state;

    use_textures(panel->textures, 0x1000);
    if (!(panel->flags & 2)) {
        if (node) {
            if (func_00230260(node) == 0xFF) {
                collect_render_node_graph(node, 1);
                node = panel->node = build_render_node_from_source(panel->source->nodes[1], 0.0f);
                panel->flags |= 2;
            }
        } else {
            node = panel->node = acquire_render_record_node(panel->source->tracks[72], 0.0f);
        }
    }
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
    cursor = panel->cursor;
    if (cursor == 0) {
        cursor = acquire_render_record_node(panel->source->tracks[125], 0.0f);
        panel->cursor = cursor;
    }
    if (cursor) {
        s32 track;
        Node *owner;

        load_default_render_state_record(&state);
        push_render_state_record(0);
        track = panel->flags & 2 ? 73 : 72;
        owner = panel->node;
        if (track != -1) {
            f32 sample[8];

            sample_render_track_c_from_segment_chain(owner->time, panel->source->tracks[track], sample, -1);
            state.position.x = sample[0] += -14.0f;
            state.position.y = sample[1] += -156.0f;
            state.position.z = sample[2];
            state.position.w = sample[3];
            sample_render_track_d_from_segment_chain(owner->time, panel->source->tracks[track], &state.color, -1);
            sample_render_effect_scale_from_segment_chain(owner->time, panel->source->tracks[track], &state.scale, -1);
            update_render_state_record(&state);
            if (panel->is_running)
                panel->time += D_0042803C;
            if (!panel->is_running || (f32)panel->track->keys[panel->key].time < panel->time) {
                panel->value = 5.0f;
            } else {
                switch (sample_short_time_track_value(panel->time, panel->track, panel->key)) {
                case 1:
                    panel->value = 0.0f;
                    break;
                case 2:
                    panel->value = 1.0f;
                    break;
                case 3:
                    panel->value = 2.0f;
                    break;
                case 4:
                    panel->value = 3.0f;
                    break;
                case 5:
                    panel->value = 4.0f;
                    break;
                case 0:
                    panel->value = 5.0f;
                    break;
                }
            }
            set_render_record_value(cursor, 1, panel->value);
            advance_render_animation_node(cursor, 0.0f);
            collect_render_queue_records(cursor);
        }
        pop_render_state_record();
    }
}
