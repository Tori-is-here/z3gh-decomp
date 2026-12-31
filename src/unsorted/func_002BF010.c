#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x10];
    f32 time;
} Node;

typedef struct Layout {
    u8 unknown_00[0x14];
    void **nodes;
    u8 unknown_18[4];
    void **tracks;
} Layout;

typedef struct Record {
    s32 frames;
    u8 unknown_04[0xC];
} Record;

typedef struct MouthTrack {
    u8 unknown_00[0x18];
    Record *records;
} MouthTrack;

typedef struct Owner {
    u8 unknown_00[0xC];
    Layout *layout;
    u8 *textures;
    MouthTrack *mouth;
} Owner;

typedef struct Panel {
    Node *cursors[3];
    Node *background;
    u8 unknown_10[0x30];
    Node *labels[3];
    u8 unknown_4C[4];
    Node *frame;
    u8 unknown_54[4];
    Node *face;
    f32 value;
    f32 time;
    s32 line;
    s8 talking;
    u8 unknown_69[0xB];
    u8 flags;
    u8 step;
} Panel;

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct State {
    Vector position;
    f32 color[4];
    f32 unknown_20[4];
    f32 scale[4];
    f32 unknown_40[4];
} State;

extern Owner *g_mode_reset_word_004284D8;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void set_resource_translation_context(u8 *, s32);
extern s32 func_00230260(Node *);
extern void collect_render_node_graph(Node *, s32);
extern Node *build_render_node_from_source(void *, f32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void load_default_render_state_record(State *);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void update_render_state_record(State *);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, void *, s32);
extern s32 sample_short_time_track_value(f32, void *, s32);
extern void set_render_record_value(Node *, s32, f32);

extern void func_002BECC0(Panel *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_002BF010(Panel *panel)
{
    Owner *owner = g_mode_reset_word_004284D8;
    Node *nodes[8] = {0};
    Node *node;
    Node *face;
    s32 i;

    nodes[0] = panel->cursors[0];
    nodes[1] = panel->cursors[1];
    nodes[2] = panel->cursors[2];
    nodes[3] = panel->background;
    nodes[4] = panel->labels[0];
    nodes[5] = panel->labels[1];
    nodes[6] = panel->labels[2];
    nodes[7] = panel->frame;
    use_textures(owner->textures, 0x1000);
    for (i = 0; i < 8; i++) {
        node = nodes[i];
        if (node == panel->background && func_00230260(node) == 0xFF && !(panel->flags & 1)) {
            collect_render_node_graph(node, 1);
            panel->flags |= 1;
            node = panel->background = build_render_node_from_source(owner->layout->nodes[0], 0.0f);
        }
        if (node != NULL) {
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records(node);
        }
    }
    face = panel->face;
    if (face != NULL) {
        State state;
        f32 position[8];
        s32 track;

        load_default_render_state_record(&state);
        push_render_state_record(NULL);
        node = panel->background;
        switch (panel->step) {
        case 1:
        case 7:
            track = 0x28;
            break;
        case 2:
        case 3:
        case 4:
        case 8:
        case 9:
        case 10:
        case 11:
            track = 0x29;
            break;
        case 5:
        case 6:
            track = 0x2B;
            break;
        }
        if (track != -1) {
            sample_render_track_c_from_segment_chain(node->time, owner->layout->tracks[track], position, -1);
            position[0] += -484.0f;
            position[1] += -292.0f;
            state.position = *(Vector *)position;
            sample_render_track_d_from_segment_chain(node->time, owner->layout->tracks[track], state.color,
                                                     -1);
            sample_render_effect_scale_from_segment_chain(node->time, owner->layout->tracks[track],
                                                          state.scale, -1);
            update_render_state_record(&state);
            if (panel->talking)
                panel->time += D_0042803C;
            if (panel->talking && !(owner->mouth->records[panel->line].frames < panel->time)) {
                switch (sample_short_time_track_value(panel->time, owner->mouth, panel->line)) {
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
            } else {
                panel->value = 5.0f;
            }
            set_render_record_value(face, 1, panel->value);
            advance_render_animation_node(face, 0.0f);
            collect_render_queue_records(face);
        }
        pop_render_state_record();
    }
    func_002BECC0(panel);
}
