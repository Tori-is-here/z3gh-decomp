#include "m2c_prelude.h"
typedef struct Vec { f32 x, y, z, w; } Vec;
typedef struct Sample { Vec value; f32 unknown_10[4]; } Sample;
typedef struct State { Vec position; Vec color; u8 unknown_20[0x10]; Vec scale; u8 unknown_40[0x10]; } State;
typedef struct Node { u8 unknown_00[0x10]; f32 time; } Node;
typedef struct Key { s32 time; s32 unknown_04[3]; } Key;
typedef struct Track { u8 unknown_00[0x18]; Key *keys; } Track;
typedef struct Source { u8 unknown_00[0x14]; void **nodes; u32 unknown_18; void **tracks; } Source;
typedef struct Panel {
    Source *source; u8 *textures; s32 unknown_08; Node *nodes[4]; u8 unknown_1C[0xC]; Node *title; s32 unknown_2C; Node *frame; Track *track;
    Node *cursor; f32 value; f32 time; s32 key; s8 is_running; u8 unknown_49[3]; u8 state;
} Panel;
extern void func_002D8C90(Panel *);
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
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
void func_002D8FA0(Panel *panel)
{
    s32 track;
    Node *owner;
    Node *cursor;
    s32 i;
    void *nodes[6] = {0};

    nodes[0] = panel->nodes[0];
    nodes[1] = panel->nodes[1];
    nodes[2] = panel->nodes[2];
    nodes[3] = panel->nodes[3];
    nodes[4] = panel->title;
    nodes[5] = panel->frame;
    use_textures(panel->textures, 0x1000);
    for (i = 0; i < 6; i++) {
        void *node = nodes[i];

        if (node != 0) {
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records(node);
        }
    }
    cursor = panel->cursor;
    if (cursor) {
        State state;

        load_default_render_state_record(&state);
        push_render_state_record(0);
        owner = panel->nodes[3];
        switch (panel->state) {
        case -1:
        case 0:
            track = -1;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            track = 13;
            break;
        case 5:
            track = 16;
            break;
        }
        if (track != -1) {
            f32 sample[8];

            sample_render_track_c_from_segment_chain(owner->time, panel->source->tracks[track], sample, -1);
            state.position.x = sample[0] += -507.0f;
            state.position.y = sample[1] += -329.0f;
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
    if (panel->state < 3)
        return;
    func_002D8C90(panel);
}
