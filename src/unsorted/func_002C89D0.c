#include "m2c_prelude.h"

typedef struct Part {
    u8 unknown_00[8];
    s32 mode;
} Part;

typedef struct Node {
    u8 unknown_00[0x10];
    f32 time;
    u8 unknown_14[0x1C];
    Part *part;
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

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct State {
    f32 position[4];
    f32 color[4];
    f32 unknown_20[4];
    f32 scale[2];
    f32 center[3];
    f32 unknown_44;
    f32 angle[2];
} State;

typedef struct Panel {
    Layout *layout;
    u8 *textures;
    s32 unknown_08;
    Node *background;
    Node *frame;
    Node *title;
    Node *help;
    Node *portrait;
    Node *banner;
    Node *cursor;
    Node *marker;
    Node *arrow;
    Node *unknown_30;
    Node *leaving[2];
    Node *rows[8][3];
    u8 unknown_9C[0xC];
    MouthTrack *mouth;
    Node *face;
    f32 value;
    f32 time;
    s32 line;
    s8 talking;
    u8 unknown_BD[2];
    u8 flags;
    u8 unknown_C0;
    u8 count;
    u8 unknown_C2[2];
    u8 step;
    u8 last_step;
    u8 unknown_C6;
    u8 total;
} Panel;

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void advance_render_animation_node(Node *, f32);
extern Node *build_render_node_from_source(void *, f32);
extern void collect_render_node_graph(Node *, s32);
extern void collect_render_queue_records(Node *);
extern s32 func_00230260(Node *);
extern void func_0022EC90(f32, void *, void *, s32);
extern void load_default_render_state_record(State *);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern s32 sample_short_time_track_value(f32, void *, s32);
extern void set_render_record_value(Node *, s32, f32);
extern void set_resource_translation_context(u8 *, s32);
extern void update_render_state_record(State *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(Node *node)
{
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
}

static inline void restart_nodes(Panel *panel)
{
    s32 i;
    s32 j;

    panel->last_step = panel->step;
    if (panel->cursor != 0)
        panel->cursor->time = D_0042803C;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 3; j++) {
            if (panel->rows[i][j] != 0)
                panel->rows[i][j]->time = D_0042803C;
        }
    }
}

/* Draws the shop screen, with the talking face and the rows of the list. */
void func_002C89D0(Panel *panel)
{
    s16 tracks[3];
    State state;
    Node *nodes[10] = {0};
    Node *face;
    s32 track;
    s32 j;
    s32 k;
    Node *node;
    s32 i;
    Node *cursor;
    Node *marker;

    nodes[0] = panel->background;
    nodes[1] = panel->frame;
    nodes[2] = panel->title;
    nodes[3] = panel->help;
    nodes[4] = panel->portrait;
    nodes[5] = panel->banner;
    nodes[6] = panel->arrow;
    nodes[7] = panel->leaving[0];
    nodes[8] = panel->leaving[1];
    nodes[9] = panel->unknown_30;
    use_textures(panel->textures, 0x2000);
    for (i = 0; i < 10; i++) {
        node = nodes[i];
        if (node != 0) {
            if (node == panel->leaving[0] || node == panel->leaving[1]) {
                if (func_00230260(node) == 0xFF) {
                    collect_render_node_graph(node, 1);
                    if (node == panel->leaving[0])
                        panel->leaving[0] = 0;
                    else
                        panel->leaving[1] = 0;
                    node = 0;
                }
            }
            if (node == panel->banner) {
                if (func_00230260(node) == 0xFF && !(panel->flags & 1)) {
                    collect_render_node_graph(node, 1);
                    panel->flags |= 1;
                    use_textures(panel->textures, 0x2000);
                    node = build_render_node_from_source(panel->layout->nodes[0], 0.0f);
                    panel->banner = node;
                }
            }
            if (node != 0)
                draw_node(node);
        }
    }
    face = panel->face;
    if (face != 0) {
        State face_state;
        f32 position[8];
        s32 face_track;

        load_default_render_state_record(&face_state);
        push_render_state_record(0);
        node = panel->portrait;
        switch (panel->step) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
            face_track = 12;
            break;
        case 7:
        case 9:
            face_track = 14;
            break;
        }
        if (face_track != -1) {
            sample_render_track_c_from_segment_chain(node->time, panel->layout->tracks[face_track], position,
                                                     -1);
            position[0] += -93.0f;
            position[1] += -336.0f;
            *(Vector *)face_state.position = *(Vector *)position;
            sample_render_track_d_from_segment_chain(node->time, panel->layout->tracks[face_track],
                                                     face_state.color, -1);
            sample_render_effect_scale_from_segment_chain(node->time, panel->layout->tracks[face_track],
                                                          face_state.scale, -1);
            update_render_state_record(&face_state);
            if (panel->talking)
                panel->time += D_0042803C;
            if (panel->talking && !(panel->mouth->records[panel->line].frames < panel->time)) {
                switch (sample_short_time_track_value(panel->time, panel->mouth, panel->line)) {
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
    if (panel->step != panel->last_step)
        restart_nodes(panel);
    cursor = panel->cursor;
    if (cursor != 0) {
        switch (panel->step) {
        case -1:
            return;
        case 0:
        case 4:
            track = 39;
            break;
        case 1:
        case 6:
        case 10:
            track = -1;
            break;
        case 2:
            track = 40;
            break;
        case 3:
            track = 41;
            break;
        case 5:
            track = 15;
            break;
        case 7:
        case 9:
            track = 17;
            break;
        case 8:
            track = 16;
            break;
        }
        load_default_render_state_record(&state);
        push_render_state_record(0);
        if ((s16)track != -1) {
            f32 position[8];

            sample_render_track_c_from_segment_chain(cursor->time, panel->layout->tracks[(s16)track],
                                                     position, -1);
            *(Vector *)state.position = *(Vector *)position;
            sample_render_track_d_from_segment_chain(cursor->time, panel->layout->tracks[(s16)track],
                                                     state.color, -1);
            sample_render_effect_scale_from_segment_chain(cursor->time, panel->layout->tracks[(s16)track],
                                                          state.scale, -1);
        }
        update_render_state_record(&state);
        draw_node(cursor);
        pop_render_state_record();
    }
    marker = panel->marker;
    if (marker != 0)
        draw_node(marker);
    for (j = 0; j < panel->count; j++) {
        switch (panel->step) {
        case 9:
            return;
        case 10:
            tracks[0] = 72;
            tracks[1] = 62;
            tracks[2] = -1;
            break;
        case 11:
        case 12:
            tracks[0] = -1;
            tracks[1] = -1;
            tracks[2] = -1;
            break;
        case 14:
        case 15:
            tracks[0] = 73;
            tracks[1] = 63;
            tracks[2] = 73;
            break;
        case 13:
            tracks[0] = -1;
            tracks[1] = -1;
            tracks[2] = j < panel->total - 1 ? -1 : 85;
            break;
        default:
            tracks[0] = -1;
            tracks[1] = -1;
            tracks[2] = -1;
            break;
        }
        for (k = 0; k < 3; k++) {
            node = panel->rows[j][k];
            if (node != 0) {
                load_default_render_state_record(&state);
                push_render_state_record(0);
                if (tracks[k] != -1) {
                    f32 position[8];
                    f32 center[8];

                    sample_render_track_c_from_segment_chain(node->time, panel->layout->tracks[tracks[k]],
                                                             position, -1);
                    state.position[0] = position[0];
                    state.position[1] = position[1];
                    state.position[2] = position[2];
                    state.position[3] = position[3];
                    sample_render_track_d_from_segment_chain(node->time, panel->layout->tracks[tracks[k]],
                                                             state.color, -1);
                    func_0022EC90(node->time, panel->layout->tracks[tracks[k]], center, -1);
                    state.center[0] = center[0];
                    state.center[1] = center[1];
                    state.center[2] = center[2];
                    state.angle[0] = center[3];
                    state.angle[1] = center[4];
                }
                update_render_state_record(&state);
                load_default_render_state_record(&state);
                if (k == 2) {
                    f32 position[8];
                    s16 number = j + 74;

                    sample_render_track_c_from_segment_chain(node->time, panel->layout->tracks[number],
                                                             position, -1);
                    state.position[0] = position[0];
                    state.position[1] = position[1];
                    state.position[2] = position[2];
                    state.position[3] = position[3];
                    sample_render_track_d_from_segment_chain(node->time, panel->layout->tracks[number],
                                                             state.color, -1);
                    sample_render_effect_scale_from_segment_chain(node->time, panel->layout->tracks[number],
                                                                  state.scale, -1);
                }
                update_render_state_record(&state);
                advance_render_animation_node(node, 1.0f);
                node->part->mode = 1;
                collect_render_queue_records(node);
                pop_render_state_record();
            }
        }
    }
}
