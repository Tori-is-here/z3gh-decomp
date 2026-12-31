#include "m2c_prelude.h"
#include "render_track_keys.h"
#include "vu_inline.h"

/* The helpers below call each other; the default depth leaves some of them as calls. */
#pragma inline_depth(4)

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct QuadPair {
    unsigned __int128 first, second;
} QuadPair;

typedef struct RenderState {
    Vector position;
    QuadPair colors;
    Vector scale, angle;
} RenderState;

typedef struct Track {
    s32 flags;
    s16 count, length;
    s16 second_count, second_length;
    u8 unknown_0C[4];
    Key *keys;
    void *values;
    Key *second_keys;
    void *second_values;
} Track;

typedef struct Event {
    s32 kind;
    s32 arguments[3];
} Event;

typedef struct EventTrack {
    s32 flags;
    s16 count, length;
    Key *keys;
    Event *events;
} EventTrack;

typedef struct Segment {
    s32 flags;
    Track *positions, *rotations;
    void *effect;
    EventTrack *events;
    s32 unknown_14;
    struct Segment *next;
    s32 length;
    Vector color;
} Segment;

typedef struct Record {
    s32 unknown_00, flags;
    u8 unknown_08[0x28];
    Vector color;
} Record;

typedef struct Node {
    Segment *segment;
    s32 flags, mask, modes;
    f32 frame;
    s32 position_index, scale_index, rotation_index, angle_index, event_index;
    struct Node *child, *next;
    Record *record;
} Node;

extern RenderState *D_004282C0;
extern s32 D_004282C8;
extern void (**D_00428314)(void *);
extern void apply_render_effect(void *, void *, void *, void *, f32);
extern void func_0022AAC0(void *, void *, void *, void *, void *);
extern void sample_render_track_a(f32, void *, void *, s32);
extern void sample_render_track_b(f32, void *, void *, s32);
extern void sample_render_track_c(f32, void *, void *, s32);
extern void sample_render_track_d(f32, void *, void *, s32);

static inline void push_state(void)
{
    RenderState *state = D_004282C0;

    D_004282C0 = state + 1;
    state[1].position = state->position;
    state[1].colors = state->colors;
    state[1].scale = state->scale;
    state[1].angle = state->angle;
    D_004282C8++;
}

static inline void pop_state(void)
{
    D_004282C8--;
    D_004282C0--;
}

static inline f32 get_time(f32 time, Track *track)
{
    f32 length;

    if (track == NULL || track->keys == NULL)
        return 0.0f;
    if (track->flags & 1) {
        s32 length = track->length;
        s32 whole = time;
        s32 left = whole % length;

        time -= (f32)whole;
        return (f32)left + time;
    }
    length = track->length;
    if (time >= length)
        return length;
    return time;
}

static inline f32 get_second_time(f32 time, Track *track)
{
    f32 length;

    if (track == NULL || track->second_keys == NULL)
        return 0.0f;
    if (track->flags & 2) {
        s32 length = track->second_length;
        s32 whole = time;
        s32 left = whole % length;

        time -= (f32)whole;
        return (f32)left + time;
    }
    length = track->second_length;
    if (time >= length)
        return length;
    return time;
}

static inline f32 get_event_time(f32 time, EventTrack *track)
{
    f32 length;

    if (track == NULL)
        return 0.0f;
    if (track->flags & 1) {
        s32 length = track->length;
        s32 whole = time;
        s32 left = whole % length;

        time -= (f32)whole;
        return (f32)left + time;
    }
    length = track->length;
    if (time >= length)
        return length;
    return time;
}

static inline s32 find_index(f32 time, Track *track, s32 hint)
{
    s32 index = -1;

    if (track != NULL && track->keys != NULL) {
        time = get_time(time, track);
        if (time == (f32)track->length)
            index = track->count - 1;
        else
            index = find_render_track_key_index(time, track->keys, track->count, hint);
    }
    return index;
}

static inline s32 find_second_index(f32 time, Track *track, s32 hint)
{
    s32 index = -1;

    if (track != NULL && track->second_keys != NULL) {
        time = get_second_time(time, track);
        if (time == (f32)track->second_length)
            index = track->second_count - 1;
        else
            index = find_render_track_key_index(time, track->second_keys, track->second_count, hint);
    }
    return index;
}

static inline s32 find_event_index(f32 time, EventTrack *track, s32 hint)
{
    s32 index = -1;

    if (track != NULL && track->keys != NULL) {
        time = get_event_time(time, track);
        if (time == (f32)track->length)
            index = track->count - 1;
        else
            index = find_render_track_key_index(time, track->keys, track->count, hint);
    }
    return index;
}

static inline void sample_a(Segment *segment, f32 time, void *output, s32 index)
{
    while (segment->next != NULL) {
        f32 length = segment->length;

        if (!(length <= time))
            break;
        segment = segment->next;
        time -= length;
    }
    sample_render_track_a(time, segment->positions, output, index);
}

static inline void sample_b(Segment *segment, f32 time, void *output, s32 index)
{
    while (segment->next != NULL) {
        f32 length = segment->length;

        if (!(length <= time))
            break;
        segment = segment->next;
        time -= length;
    }
    sample_render_track_b(time, segment->rotations, output, index);
}

static inline void sample_c(Segment *segment, f32 time, void *output, s32 index)
{
    while (segment->next != NULL) {
        f32 length = segment->length;

        if (!(length <= time))
            break;
        segment = segment->next;
        time -= length;
    }
    sample_render_track_c(time, segment->positions, output, index);
}

static inline void sample_d(Segment *segment, f32 time, void *output, s32 index)
{
    while (segment->next != NULL) {
        f32 length = segment->length;

        if (!(length <= time))
            break;
        segment = segment->next;
        time -= length;
    }
    sample_render_track_d(time, segment->rotations, output, index);
}

static inline Event *get_event(f32 time, EventTrack *track, s32 index)
{
    Event *event = NULL;

    if (track != NULL && track->keys != NULL) {
        time = get_event_time(time, track);
        if (index < 0) {
            if (time == (f32)track->length)
                index = track->count - 1;
            else
                index = find_render_track_key_index(time, track->keys, track->count, -1);
        }
        event = &track->events[index];
    }
    return event;
}

static inline void run_event(Segment *segment, f32 time, s32 index)
{
    Event *event;

    while (segment->next != NULL) {
        f32 length = segment->length;

        if (!(length <= time))
            break;
        segment = segment->next;
        time -= length;
    }
    event = get_event(time, segment->events, index);
    if (event != NULL && event->kind >= 0 && D_00428314[event->kind] != NULL)
        D_00428314[event->kind](event->arguments);
}

static inline s32 get_direction(s32 step)
{
    if (step > 0)
        return -1;
    return 1;
}

static inline s32 is_clear(Vector *vector)
{
    return vector->x == 0.0f && vector->z == 0.0f && vector->y == 0.0f && vector->w == 0.0f;
}

/* Moves one node of a render animation on, runs its events and builds its render record, then does the same
 * for its children. */
void update_render_animation_node(Node *node)
{
    f32 position[8];
    f32 rotation[8];
    f32 scale[8];
    f32 angle[8];
    Segment *segment;
    Record *record;
    f32 time;
    s32 index;

    if (node->child != NULL)
        update_render_animation_node(node->child);
    if (node->modes & 1)
        segment = node->segment;
    else if (node->modes & 2)
        segment = (Segment *)node->segment->events;
    push_state();
    if (segment != NULL && (node->flags & 2)) {
        time = node->frame;
        while (segment->next != NULL) {
            f32 length = segment->length;

            if (!(length <= time))
                break;
            segment = segment->next;
            time -= length;
        }
        node->position_index = find_index(time, segment->positions, node->position_index);
        sample_a(segment, time, position, node->position_index);
        node->rotation_index = find_index(time, segment->rotations, node->rotation_index);
        sample_b(segment, time, rotation, node->rotation_index);
        node->scale_index = find_second_index(time, segment->positions, node->scale_index);
        sample_c(segment, time, scale, node->scale_index);
        node->angle_index = find_second_index(time, segment->rotations, node->angle_index);
        sample_d(segment, time, angle, node->angle_index);
        index = find_event_index(time, segment->events, node->event_index);
        if (index >= 0) {
            if (index == node->event_index) {
                if (segment->events->keys[index].kind == 1)
                    run_event(segment, time, index);
            } else {
                s32 step = index - node->event_index;

                while (step != 0) {
                    run_event(segment, time, node->event_index + step);
                    step += get_direction(step);
                }
            }
        }
        node->event_index = index;
        record = node->record;
        if (is_clear(&segment->color)) {
            if (segment->effect != NULL)
                apply_render_effect(segment->effect, scale, angle, position, time);
            if (node->next != NULL)
                update_render_animation_node(node->next);
            pop_state();
            return;
        }
        vu_copy(&record->color, &segment->color);
        record->flags |= 1;
        record->flags |= segment->flags & 6;
        func_0022AAC0(record, scale, angle, position, rotation);
        if (segment->effect != NULL)
            apply_render_effect(segment->effect, scale, angle, position, time);
        node->flags ^= 2;
    }
    if (node->next != NULL)
        update_render_animation_node(node->next);
    pop_state();
}
