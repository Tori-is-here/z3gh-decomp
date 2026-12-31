#include "m2c_prelude.h"

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec;

typedef struct Sample {
    Vec value;
    f32 unknown_10[4];
} Sample;

typedef struct State {
    Vec position;
    Vec color;
    u8 unknown_20[0x10];
    Vec scale;
    u8 unknown_40[0x10];
} State;

typedef struct Node {
    u8 unknown_00[0x10];
    f32 time;
} Node;

typedef struct Source {
    u8 unknown_00[0x1C];
    void **tracks;
} Source;

typedef struct Panel {
    Source *source;
    u8 unknown_04[0x18];
    Node *nodes[3];
    u8 unknown_28[4];
    Node *cursor;
    u8 unknown_30[0x1A];
    u8 selected;
    u8 unknown_4B;
    u8 state;
    u8 previous;
} Panel;

extern f32 D_0042803C;
extern void load_default_render_state_record(State *);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void update_render_state_record(State *);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, void *, s32);

static inline void *get_track(Panel *panel, s32 number)
{
    return panel->source->tracks[number];
}

static inline void draw_node(Node *node)
{
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
}

/* Draws the three pictures of a menu and its cursor. */
void func_002D8C90(Panel *panel)
{
    State state;
    s16 track;
    s32 i;
    s32 k;
    Node *cursor;
    if (panel->state != panel->previous) {
        panel->previous = panel->state;
        for (k = 0; k < 3; k++) {
            if (panel->nodes[k])
                panel->nodes[k]->time = D_0042803C;
        }
    }
    switch ((s32)panel->state) {
    case -1:
    case 0:
    case 1:
    case 2:
        return;
    case 3:
        track = 27;
        break;
    case 4:
    case 6:
        track = -1;
        break;
    case 5:
        break;
    }
    for (i = 0; i < 3; i++) {
        if (panel->nodes[i]) {
            Node *node = panel->nodes[i];
            f32 brightness;
            load_default_render_state_record(&state);
            push_render_state_record(0);
            if (panel->state == 5) {
                if (panel->selected == i)
                    track = 28;
                else
                    track = 29;
            }
            if (track != (-1)) {
                Sample sample;
                sample_render_track_c_from_segment_chain(node->time, panel->source->tracks[track], &sample,
                                                         -1);
                state.position.x = sample.value.x;
                state.position.y = sample.value.y;
                state.position.z = sample.value.z;
                state.position.w = sample.value.w;
                sample_render_track_d_from_segment_chain(node->time, panel->source->tracks[track],
                                                         &state.color, -1);
                sample_render_effect_scale_from_segment_chain(node->time, panel->source->tracks[track],
                                                              &state.scale, -1);
            }
            brightness = (panel->selected == i) ? (1.0f) : (0.5f);
            state.color.x = (state.color.y = (state.color.z = brightness));
            update_render_state_record(&state);
            draw_node(node);
            pop_render_state_record();
        }
    }
    if (panel->state >= 4) {
        cursor = panel->cursor;
        if (cursor) {
            Sample sample;
            load_default_render_state_record(&state);
            push_render_state_record(0);
            sample_render_track_c_from_segment_chain(0.0f, get_track(panel, panel->selected + 30), &sample,
                                                     -1);
            state.position.x = sample.value.x;
            state.position.y = sample.value.y;
            state.position.z = sample.value.z;
            state.position.w = sample.value.w;
            update_render_state_record(&state);
            draw_node(cursor);
            pop_render_state_record();
        }
    }
}
