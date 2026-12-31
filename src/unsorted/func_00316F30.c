#include "m2c_prelude.h"

typedef struct Node {
    void *track;
    u8 unknown_04[0xC];
    f32 frame;
} Node;

typedef struct Record {
    u8 unknown_00[0x1C];
    u8 offset[4];
    f32 position[3];
    u8 unknown_2C[0x24];
    f32 color[4];
} Record;

typedef struct Bank {
    u8 unknown_00[0x1C];
    void **timelines;
} Bank;

typedef struct Files {
    u8 unknown_00[8];
    Bank *bank;
} Files;

typedef struct Row {
    s8 number;
    Node *nodes[4];
    Record *digits[8];
} Row;

typedef struct Menu {
    u8 unknown_00[4];
    s16 mode, previous_mode;
    u8 unknown_08[3];
    s8 side;
    u8 unknown_0C[6];
    s16 selected, first;
    s16 timer;
    f32 brightness;
    u8 unknown_1C[0x4C];
    Node *cursor;
    Row rows[8];
} Menu;

typedef struct State {
    f32 position[4];
    f32 color[8];
    f32 scale[8];
} State;

typedef struct Sample {
    f32 values[4];
    u8 offset[4];
    s32 unknown_14[3];
} Sample;

extern Files *D_00428574;
extern f32 D_0042803C;
extern void advance_render_animation_node(void *, f32);
extern void append_render_queue_record(void *);
extern void collect_render_queue_records(void *);
extern void load_default_render_state_record(State *);
extern void pop_render_state_record(void);
extern void push_render_state_record(State *);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, f32 *, s32);
extern void sample_render_track_c_from_segment_chain(void *, void *, s32, f32);
extern void sample_render_track_d_from_segment_chain(void *, void *, s32, f32);
extern void update_render_state_record(State *);

static inline void sample_state(State *state, f32 *position, Files *files, s16 track, f32 time)
{
    sample_render_track_c_from_segment_chain(files->bank->timelines[track], position, -1, time);
    state->position[0] = position[0];
    state->position[1] = position[1];
    state->position[2] = position[2];
    state->position[3] = position[3];
    sample_render_track_d_from_segment_chain(files->bank->timelines[track], state->color, -1, time);
    sample_render_effect_scale_from_segment_chain(time, files->bank->timelines[track], state->scale, -1);
}

static inline void sample_node_state(State *state, f32 *position, Files *files, s16 track, Node *node)
{
    sample_render_track_c_from_segment_chain(files->bank->timelines[track], position, -1, node->frame);
    state->position[0] = position[0];
    state->position[1] = position[1];
    state->position[2] = position[2];
    state->position[3] = position[3];
    sample_render_track_d_from_segment_chain(files->bank->timelines[track], state->color, -1, node->frame);
    sample_render_effect_scale_from_segment_chain(node->frame, files->bank->timelines[track], state->scale,
                                                  -1);
}

/* Draws the rows of a menu list with their numbers, and the cursor beside the chosen row. */
void func_00316F30(Menu *menu)
{
    Files *files = D_00428574;
    s16 tracks[4] = {-1, -1, 121, 120};
    s16 tables[2][3] = {{72, 204, 203}, {72, 204, 205}};
    State state;
    Node *node;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    s16 track;
    f32 brightness;

    if (menu->mode != menu->previous_mode) {
        menu->previous_mode = menu->mode;
        for (i = 0; i < 8; i++) {
            Node *nodes[4] = {0};
            s32 j;

            nodes[0] = menu->rows[i].nodes[0];
            nodes[1] = menu->rows[i].nodes[1];
            nodes[2] = menu->rows[i].nodes[2];
            nodes[3] = menu->rows[i].nodes[3];
            for (j = 0; j < 4; j++) {
                if (nodes[j] != NULL)
                    nodes[j]->frame = D_0042803C;
            }
        }
    }
    if ((menu->timer >> 2) < 8)
        menu->timer++;
    count = menu->timer >> 2;
    if (menu->mode == 3) {
        if (!(menu->brightness <= 0.4f))
            menu->brightness -= 0.05f;
        else
            menu->brightness = 0.4f;
    } else {
        if (menu->brightness < 1.0f)
            menu->brightness += 0.05f;
        else
            menu->brightness = 1.0f;
    }
    for (i = 0; i < count; i++) {
        Row *row = &menu->rows[i];
        Node *nodes[4] = {0};

        nodes[0] = row->nodes[0];
        nodes[1] = row->nodes[1];
        nodes[2] = row->nodes[2];
        nodes[3] = row->nodes[3];
        if (row->number != -1) {
            s16 place = menu->side == 0 ? 0x36 + i : 0xAA + i;
            f32 position[8];
            f32 origin[8];
            f32 offset[8];
            Sample color;

            for (j = 0; j < 4; j++) {
                Node *node = nodes[j];
                s16 base = tracks[j];

                if (node != NULL) {
                    if (menu->rows[0].nodes[0] != NULL && i != 0)
                        node->frame = menu->rows[0].nodes[0]->frame - D_0042803C;
                    load_default_render_state_record(&state);
                    push_render_state_record(NULL);
                    if (base != -1)
                        sample_state(&state, position, files, base, 0.0f);
                    update_render_state_record(&state);
                    load_default_render_state_record(&state);
                    sample_state(&state, position, files, place, 0.0f);
                    update_render_state_record(&state);
                    brightness = 1.0f;
                    switch (menu->mode) {
                    case 0:
                        return;
                    case 1:
                        track = tables[menu->side][0];
                        break;
                    case 2:
                        track = -1;
                        break;
                    case 3:
                        if (i == menu->selected - menu->first) {
                            track = tables[menu->side][1];
                        } else {
                            brightness = menu->brightness;
                            track = -1;
                        }
                        break;
                    case 4:
                        track = tables[menu->side][2];
                        break;
                    }
                    load_default_render_state_record(&state);
                    if (track != -1)
                        sample_node_state(&state, position, files, track, node);
                    update_render_state_record(&state);
                    load_default_render_state_record(&state);
                    state.color[2] = brightness;
                    state.color[1] = brightness;
                    state.color[0] = brightness;
                    update_render_state_record(&state);
                    advance_render_animation_node(node, 1.0f);
                    collect_render_queue_records(node);
                    pop_render_state_record();
                }
            }
            node = row->nodes[0];
            load_default_render_state_record(&state);
            push_render_state_record(NULL);
            track = menu->side ? 0xBD + i : 0x89 + i;
            sample_render_track_c_from_segment_chain(files->bank->timelines[track], origin, -1, 0.0f);
            brightness = 1.0f;
            switch (menu->mode) {
            case 1:
                track = tables[menu->side][0];
                break;
            case 2:
                track = -1;
                break;
            case 3:
                if (i == menu->selected - menu->first) {
                    track = tables[menu->side][1];
                } else {
                    brightness = menu->brightness;
                    track = -1;
                }
                break;
            case 4:
                track = tables[menu->side][2];
                break;
            }
            if (track != -1) {
                sample_render_track_c_from_segment_chain(files->bank->timelines[track], offset, -1,
                                                         node->frame);
                sample_render_track_d_from_segment_chain(files->bank->timelines[track], &color, -1,
                                                         node->frame);
            }
            for (k = 0; k < 8; k++) {
                Record *digit = row->digits[k];

                if (digit != NULL) {
                    digit->position[0] = origin[0] + (f32)(k * 18);
                    digit->position[1] = origin[1];
                    digit->position[2] = origin[2];
                    digit->color[0] = brightness;
                    digit->color[1] = brightness;
                    digit->color[2] = brightness;
                    digit->color[3] = 1.0f;
                    if (track != -1) {
                        digit->position[0] += offset[0];
                        digit->position[1] += offset[1];
                        digit->position[2] += offset[2];
                        digit->color[0] = color.values[0];
                        digit->color[1] = color.values[1];
                        digit->color[2] = color.values[2];
                        digit->color[3] = color.values[3];
                        digit->color[0] = color.values[0];
                        digit->color[1] = color.values[1];
                        digit->color[2] = color.values[2];
                        digit->color[3] = color.values[3];
                        digit->offset[0] = color.offset[0];
                        digit->offset[1] = color.offset[1];
                        digit->offset[2] = color.offset[2];
                        digit->offset[3] = color.offset[3];
                    }
                    append_render_queue_record(digit);
                }
            }
            pop_render_state_record();
        }
    }
    if (count >= 8) {
        node = menu->cursor;
        if (node == NULL)
            return;
        {
            f32 position[8];
            s16 base = menu->side == 0 ? 0x40 : 0xB2;
            s16 place = base + (s16)(menu->selected - menu->first);

            load_default_render_state_record(&state);
            push_render_state_record(NULL);
            sample_state(&state, position, files, place, 0.0f);
            update_render_state_record(&state);
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records(node);
            pop_render_state_record();
        }
    }
}
