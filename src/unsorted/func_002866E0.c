#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x10];
    f32 frame;
} Node;

typedef struct Bank {
    u8 unknown_00[0x1C];
    void **timelines;
} Bank;

typedef struct Files {
    u8 unknown_00[8];
    Bank *bank;
    u8 *textures;
} Files;

typedef struct Path {
    void *track;
    u8 unknown_04[0xC];
    f32 frame;
} Path;

typedef struct Panel {
    u8 selected;
    u8 unknown_01[3];
    s8 side;
    u8 unknown_05[3];
    u8 mode;
    u8 previous_mode;
    u8 unknown_0A[0xA];
    Node *background[2];
    Path *title;
    Node *cursor;
    Node *options[3];
    Node *frame[2];
    Node *overlay;
    Node *banner;
    Node *decorations[7];
} Panel;

typedef struct State {
    f32 color[4];
    f32 position[8];
    f32 scale[8];
} State;

extern Files *g_mode_reset_word_004283BC;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void *memcpy(void *, const void *, u32);
extern void func_00134600(s32, s32);
extern void flush_render_queue_records(void);
extern void advance_render_animation_node(void *, f32);
extern void apply_render_position_vector(f32 *);
extern void collect_render_queue_records(void *);
extern void load_default_render_state_record(State *);
extern void pop_render_state_record(void);
extern void push_render_state_record(State *);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, f32 *, s32);
extern void sample_render_track_c_from_segment_chain(void *, f32 *, s32, f32);
extern void sample_render_track_d_from_segment_chain(void *, f32 *, s32, f32);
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

static inline void draw_node(void *node)
{
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
}

static inline void clear_color(void)
{
    u32 zero = 0;
    u32 color;

    memcpy(&color, &zero, 4);
}

void func_002866E0(Panel *panel)
{
    f32 position[8];
    Files *files = g_mode_reset_word_004283BC;
    s32 i;
    s32 k;
    s32 m;
    s16 track;
    s16 cursor_track;
    s16 overlay_track;
    f32 brightness;
    Node *node;
    s32 j;

    flush_render_queue_records();
    func_00134600(0, 0);
    use_textures(files->textures, 0x6000);
    {
        void *nodes[5] = {0};
        State state;

        nodes[0] = panel->background[0];
        nodes[1] = panel->background[1];
        nodes[2] = panel->title;
        nodes[3] = panel->frame[0];
        nodes[4] = panel->frame[1];
        for (i = 0; i < 5; i++) {
            node = nodes[i];
            if (node)
                draw_node(node);
        }
        load_default_render_state_record(0);
        push_render_state_record(0);
        if (panel->title) {
            sample_render_track_c_from_segment_chain(panel->title->track, position, -1, panel->title->frame);
            apply_render_position_vector(position);
        }
        node = panel->banner;
        if (node)
            draw_node(node);
        for (k = 0; k < 7; k++) {
            node = panel->decorations[k];
            if (node) {
                push_render_state_record(0);
                sample_render_track_c_from_segment_chain(files->bank->timelines[16 + k], position, -1, 20.0f);
                apply_render_position_vector(position);
                advance_render_animation_node(node, 1.0f);
                pop_render_state_record();
                collect_render_queue_records(node);
            }
        }
        pop_render_state_record();
        if (panel->mode != panel->previous_mode) {
            panel->previous_mode = panel->mode;
            for (j = 0; j < 3; j++)
                if (panel->options[j])
                    panel->options[j]->frame = D_0042803C;
        }
        load_default_render_state_record(&state);
        clear_color();
        push_render_state_record(0);
        update_render_state_record(&state);
        for (m = 0; m < 3; m++) {
            node = panel->options[m];
            if (node) {
                switch (panel->mode) {
                case 0:
                    return;
                case 1:
                    track = panel->side ? 0x25 : 0x1F;
                    break;
                case 2:
                    track = -1;
                    break;
                case 3:
                    track = panel->side ? 0x27 : 0x20;
                    break;
                case 4:
                    track = panel->side ? 0x26 : 0x1E;
                    break;
                }
                if (track != -1) {
                    f32 color[8];

                    sample_render_track_c_from_segment_chain(files->bank->timelines[track], color, -1,
                                                             node->frame);
                    state.color[0] = color[0];
                    state.color[1] = color[1];
                    state.color[2] = color[2];
                    state.color[3] = color[3];
                    sample_render_track_d_from_segment_chain(files->bank->timelines[track], state.position,
                                                             -1, node->frame);
                    sample_render_effect_scale_from_segment_chain(node->frame, files->bank->timelines[track],
                                                                  state.scale, -1);
                }
                push_render_state_record(0);
                if (panel->selected == m)
                    brightness = 1.0f;
                else
                    brightness = 0.5f;
                state.position[2] = brightness;
                state.position[1] = brightness;
                state.position[0] = brightness;
                update_render_state_record(&state);
                advance_render_animation_node(node, 1.0f);
                pop_render_state_record();
                collect_render_queue_records(node);
            }
        }
        load_default_render_state_record(&state);
        node = panel->cursor;
        if (node) {
            switch (panel->mode) {
            case 0:
                return;
            case 1:
                cursor_track = panel->side ? 0x25 : 0x1F;
                break;
            case 2:
                cursor_track = -1;
                break;
            case 3:
                cursor_track = panel->side ? 0x27 : 0x20;
                break;
            case 4:
                cursor_track = panel->side ? 0x26 : 0x1E;
                break;
            }
            if (cursor_track != -1) {
                f32 cursor_color[8];

                sample_render_track_c_from_segment_chain(files->bank->timelines[cursor_track], cursor_color,
                                                         -1, node->frame);
                state.color[0] = cursor_color[0];
                state.color[1] = cursor_color[1];
                state.color[2] = cursor_color[2];
                state.color[3] = cursor_color[3];
                sample_render_track_d_from_segment_chain(files->bank->timelines[cursor_track], state.position,
                                                         -1, node->frame);
                sample_render_effect_scale_from_segment_chain(
                    node->frame, files->bank->timelines[cursor_track], state.scale, -1);
            }
            push_render_state_record(0);
            update_render_state_record(&state);
            advance_render_animation_node(node, 1.0f);
            pop_render_state_record();
            collect_render_queue_records(node);
        }
        node = panel->overlay;
        if (node) {
            overlay_track = panel->side ? 0x28 : 0x21;
            load_default_render_state_record(&state);
            push_render_state_record(0);
            sample_render_track_c_from_segment_chain(files->bank->timelines[overlay_track + panel->selected],
                                                     position, -1, 0.0f);
            state.color[0] = position[0];
            state.color[1] = position[1];
            state.color[2] = position[2];
            state.color[3] = position[3];
            update_render_state_record(&state);
            draw_node(node);
            pop_render_state_record();
        }
        pop_render_state_record();
    }
}
