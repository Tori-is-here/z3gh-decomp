#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x10];
    f32 time;
    u8 unknown_14[0xC];
    f32 position[3];
    u8 unknown_2C[0x24];
    f32 color[4];
} Node;

typedef struct Tile {
    s8 available;
    u8 unknown_01[3];
    Node *thumbnail;
    Node *separator;
    Node *tens;
    Node *ones;
    Node *caption;
    Node *letters[8];
} Tile;

typedef struct Layout {
    u8 unknown_00[0x1C];
    void **tracks;
} Layout;

typedef struct State {
    f32 position[4];
    f32 color[4];
    f32 unknown_20[4];
    f32 scale[2];
    f32 center[3];
    f32 unknown_44;
    f32 angle[2];
} State;

typedef struct Gallery {
    u8 unknown_00[4];
    s16 mode;
    s16 last_mode;
    s16 is_right;
    u8 unknown_0A[6];
    s16 row;
    s16 first_row;
    s16 other_row;
    s16 first_other_row;
    s16 shown;
    u8 unknown_1A[0x5E];
    Node *cursor;
    Node *banner;
    Tile tiles[8];
    Layout *layout;
    u8 *textures;
} Gallery;

extern f32 D_0042803C;
extern void advance_render_animation_node(Node *, f32);
extern void append_render_queue_record(Node *);
extern void collect_render_queue_records(Node *);
extern void load_default_render_state_record(State *);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void update_render_state_record(State *);

static inline void draw_node(Node *node)
{
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
}

/* Takes the position, the colour and the size from a track. */
#define PLACE(time_, track_)                                                                                 \
    sample_render_track_c_from_segment_chain(time_, gallery->layout->tracks[track_], position, -1);          \
    state.position[0] = position[0];                                                                         \
    state.position[1] = position[1];                                                                         \
    state.position[2] = position[2];                                                                         \
    state.position[3] = position[3];                                                                         \
    sample_render_track_d_from_segment_chain(time_, gallery->layout->tracks[track_], state.color, -1);       \
    sample_render_effect_scale_from_segment_chain(time_, gallery->layout->tracks[track_], state.scale, -1);

/* Draws the list of eight rows: the picture and the number of each row with its name, then the cursor and the
 * banner. Every part follows the tracks of the current mode. */
void func_002F7460(Gallery *gallery, s8 shows_names)
{
    s16 places[4] = {-1, -1, 121, 120};
    State state;
    s16 tracks[4][5] = {{72, 74, 73}, {113, 114, 114}, {116, 118, 118}, {117, 119, 119}};
    Tile *tile;
    s32 count;
    s32 i;
    s32 j;
    s16 track;

    if (gallery->mode != gallery->last_mode) {
        s32 i;
        s32 j;

        gallery->last_mode = gallery->mode;
        for (i = 0; i < 8; i++) {
            Node *nodes[5] = {0};

            nodes[0] = gallery->tiles[i].thumbnail;
            nodes[1] = gallery->tiles[i].caption;
            nodes[2] = gallery->tiles[i].separator;
            nodes[3] = gallery->tiles[i].tens;
            nodes[4] = gallery->tiles[i].ones;
            for (j = 0; j < 5; j++) {
                if (nodes[j] != NULL)
                    nodes[j]->time = D_0042803C;
            }
        }
        if (gallery->banner != NULL)
            gallery->banner->time = D_0042803C;
    }
    if (gallery->shown >> 2 < 8)
        gallery->shown++;
    count = gallery->shown >> 2;
    for (i = 0; i < count; i++) {
        tile = &gallery->tiles[i];
        {
            Node *nodes[4] = {0};
            s16 base;
            Node *node;

            nodes[0] = tile->thumbnail;
            nodes[1] = tile->separator;
            nodes[2] = tile->tens;
            nodes[3] = tile->ones;
            if (tile->available == -1)
                continue;
            base = i + 54;
            for (j = 0; j < 4; j++) {
                s16 place;

                node = nodes[j];
                place = places[j];
                if (node != NULL) {
                    f32 position[8];
                    f32 light;

                    if (gallery->tiles[0].thumbnail != NULL && i != 0)
                        node->time = gallery->tiles[0].thumbnail->time - D_0042803C;
                    load_default_render_state_record(&state);
                    push_render_state_record(0);
                    if (place != -1) {
                        PLACE(0.0f, place)
                    }
                    update_render_state_record(&state);
                    load_default_render_state_record(&state);
                    PLACE(0.0f, base)
                    update_render_state_record(&state);
                    switch (gallery->mode) {
                    case 0:
                        return;
                    case 1:
                        track = tracks[j][0];
                        break;
                    case 2:
                    case 3:
                        track = -1;
                        break;
                    case 4:
                        if (gallery->is_right == 0) {
                            if (i == gallery->row - gallery->first_row)
                                track = tracks[j][1];
                            else
                                track = tracks[j][2];
                        } else {
                            if (i == gallery->other_row - gallery->first_other_row)
                                track = tracks[j][1];
                            else
                                track = tracks[j][2];
                        }
                        break;
                    case 5:
                        track = 203;
                        break;
                    }
                    load_default_render_state_record(&state);
                    if (track != -1) {
                        PLACE(node->time, track)
                    }
                    light = tile->available == 0 ? 1.0f : 0.4f;
                    state.color[0] = state.color[1] = state.color[2] = light;
                    update_render_state_record(&state);
                    draw_node(node);
                    pop_render_state_record();
                }
            }
            {
                s16 place = i + 64;

                node = tile->caption;
                if (node != NULL) {
                    f32 position[8];
                    f32 light;

                    if (gallery->tiles[0].thumbnail != NULL && i != 0)
                        node->time = gallery->tiles[0].thumbnail->time - D_0042803C;
                    load_default_render_state_record(&state);
                    push_render_state_record(0);
                    switch (gallery->mode) {
                    case 0:
                        return;
                    case 1:
                        track = 72;
                        break;
                    case 2:
                    case 3:
                        track = -1;
                        break;
                    case 4:
                        if (i == gallery->row - gallery->first_row)
                            track = 74;
                        else
                            track = 73;
                        break;
                    case 5:
                        track = 203;
                        break;
                    }
                    load_default_render_state_record(&state);
                    if (track != -1) {
                        PLACE(node->time, (s16)track)
                    }
                    light = tile->available == 0 ? 1.0f : 0.4f;
                    state.color[0] = state.color[1] = state.color[2] = light;
                    update_render_state_record(&state);
                    load_default_render_state_record(&state);
                    PLACE(0.0f, place)
                    update_render_state_record(&state);
                    draw_node(node);
                    pop_render_state_record();
                }
            }
            if (shows_names) {
                f32 start[8];
                f32 position[8];
                f32 color[8];
                s32 k;

                node = tile->thumbnail;
                load_default_render_state_record(&state);
                push_render_state_record(0);
                track = i + 137;
                sample_render_track_c_from_segment_chain(0.0f, gallery->layout->tracks[track], start, -1);
                switch (gallery->mode) {
                case 1:
                    track = 72;
                    break;
                case 2:
                case 3:
                    track = -1;
                    break;
                case 4:
                    if (i == gallery->row - gallery->first_row)
                        track = 74;
                    else
                        track = 73;
                    break;
                case 5:
                    track = 203;
                    break;
                }
                if (track != -1) {
                    sample_render_track_c_from_segment_chain(node->time, gallery->layout->tracks[track],
                                                             position, -1);
                    sample_render_track_d_from_segment_chain(node->time, gallery->layout->tracks[track],
                                                             color, -1);
                }
                for (k = 0; k < 8; k++) {
                    Node *letter = tile->letters[k];

                    if (letter != NULL) {
                        letter->position[0] = start[0] + k * 18;
                        letter->position[1] = start[1];
                        letter->position[2] = start[2];
                        letter->color[0] = 1.0f;
                        letter->color[1] = 1.0f;
                        letter->color[2] = 1.0f;
                        letter->color[3] = 1.0f;
                        if (track != -1) {
                            letter->position[0] += position[0];
                            letter->position[1] += position[1];
                            letter->position[2] += position[2];
                            letter->color[0] = color[0];
                            letter->color[1] = color[1];
                            letter->color[2] = color[2];
                            letter->color[3] = color[3];
                        }
                        append_render_queue_record(letter);
                    }
                }
                pop_render_state_record();
            }
        }
    }
    if (count >= 8) {
        Node *node = gallery->cursor;

        if (node != NULL) {
            f32 position[8];
            s16 row;

            track = 64;
            row = gallery->is_right == 0 ? gallery->row - gallery->first_row
                                         : gallery->other_row - gallery->first_other_row;
            track += row;

            load_default_render_state_record(&state);
            push_render_state_record(0);
            PLACE(0.0f, track)
            update_render_state_record(&state);
            draw_node(node);
            pop_render_state_record();
        }
        node = gallery->banner;
        if (node == NULL)
            return;
        {
            f32 position[8];

            switch (gallery->mode) {
            case 1:
                return;
            case 2:
            case 3:
                track = 136;
                break;
            case 4:
                track = 146;
                break;
            case 5:
                track = 145;
                break;
            }
            if (gallery->tiles[0].thumbnail != NULL)
                node->time = gallery->tiles[0].thumbnail->time - D_0042803C;
            load_default_render_state_record(&state);
            push_render_state_record(0);
            PLACE(node->time, track)
            update_render_state_record(&state);
            draw_node(node);
            pop_render_state_record();
        }
    }
}
