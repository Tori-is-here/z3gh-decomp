#include "m2c_prelude.h"

typedef struct Actor Actor;

typedef struct {
    u8 unknown_00[0x1E];
    s16 length;
} Track;

struct Actor {
    u8 unknown_0000[0x650];
    u8 track[0x538];
    void *motion;
    u8 unknown_0B8C[0x120];
    s16 kind;
    u8 unknown_0CAE[0x22];
    u8 other_track[0x680];
    s32 index;
    Actor *opponent;
    u8 unknown_1358[8];
    u8 input[0x30];
    f32 view[2];
    f32 other_view[2];
    f32 view_depth;
    s16 input_kind;
    u8 unknown_13A6[0x416];
    s32 unknown_17BC;
    f32 start;
    f32 step;
    u8 unknown_17C8[4];
    f32 first;
    f32 last;
    u8 unknown_17D4[0x20];
    s32 unknown_17F4;
    u8 unknown_17F8[4];
    s16 unknown_17FC;
    u8 unknown_17FE[0x6A];
    s32 unknown_1868;
    u8 unknown_186C[0x2C];
    s32 frame;
    u8 unknown_189C[8];
    f32 speed;
    u8 unknown_18A8[0x44C];
    Track *current;
    u8 unknown_1CF8[0x2F8];
    s16 action;
    u8 unknown_1FF2[6];
    s8 control;
    u8 unknown_1FF9[0xE];
    u8 is_done;
    u8 unknown_2008[0x28];
};

typedef struct {
    u8 unknown_0000[0x830];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 count;
    Actor *order[4];
    s32 is_paused;
    u8 unknown_8930[8];
    s32 mode;
    u8 unknown_893C[0x48];
    s16 is_stopped;
    u8 unknown_8986[0x30];
    s8 first;
    u8 unknown_89B7[0x13B];
    s8 is_limited;
    s8 side;
    u8 unknown_8AF4[5];
    s8 is_hidden;
} RenderData;
typedef struct Node Node;

struct Node {
    f32 x, y, z;
    u8 unknown_0C[0x14];
    f32 radius;
    u8 unknown_24[4];
    s32 (*callback)(void *, s32, s32);
    void *owner;
    u8 unknown_30[8];
    u32 flags;
    Node *next;
};

typedef struct {
    u8 unknown_00[0x15];
    u8 kind;
    u8 unknown_16[0x12];
} Action;

extern RenderData *g_render_data_base;
extern Action g_character_action_metadata_records[];
extern s32 func_001C4500(void);
extern void func_001C4E90(void);
extern Node *func_001EAB70(void);
extern void func_001EAC50(void);
extern f32 func_002005D0(f32, f32);
extern s32 func_001DC4C0(Actor *);
extern void func_001DC810(Actor *);
extern void func_001DC360(Actor *);
extern void func_001DEF20(Actor *);
extern void func_001DFB50(Actor *);
extern s32 func_001C1D20(Actor *);
extern void func_001C4140(Actor *);
extern void func_001AD910(void *);
extern void func_001AC5A0(void *);
extern void func_001ACB70(void *);
extern void func_001D9C50(Actor *, s32);
extern void snapshot_character_animation_cached_state(Actor *);
extern void snapshot_character_animation_phase_values(Actor *);
extern void advance_character_animation_track_request(void *);
extern void copy_motion_alternate_to_primary(void *);
extern void initialize_character_animation_record_pair(Actor *);
extern s32 select_character_pair_motion_response(Actor *);
extern void dispatch_character_action_callback(s32, Actor **);
extern void process_character_motion_event_actions(Actor *);
extern void find_character_motion_event_proximity(Actor *);
extern void build_character_shot_control_candidates(Actor *);
extern void update_character_view_projection_coordinates(Actor *);
extern void reset_character_animation_request_state(Actor *);
extern void cancel_character_animation_transition(Actor *);
extern void stop_character_timed_flag_state(Actor *);
extern void release_character_animation_rpc_state_if_active(Actor *);
extern void copy_character_motion_adjustment_node_vectors(Actor *);
extern void refresh_character_animation_binding_if_ready(Actor *);
extern void thunk_FUN_001E9580(Actor *);
extern void update_character_timed_flag_state(Actor *);

#define MAX(a, b) ((a) > (b) ? (a) : (b))

static inline void start_animations(RenderData *render, Actor *actors)
{
    s32 i;
    for (i = 0; i < render->count; i++) {
        snapshot_character_animation_cached_state(&actors[i]);
        snapshot_character_animation_phase_values(&actors[i]);
        func_001DC360(&actors[i]);
        advance_character_animation_track_request(actors[i].track);
        advance_character_animation_track_request(actors[i].other_track);
    }
}

static inline void choose_first(RenderData *render, Actor *actors)
{
    s32 i;
    for (i = 0; i < render->count; i++) {
        if (actors[i].kind == 27 || actors[i].kind == 29) {
            render->first = func_001C4500();
            break;
        }
        if (actors[i].kind == 9 && actors[i].opponent->kind == 11) {
            render->first = i;
            break;
        }
    }
}

static inline void set_order(RenderData *render)
{
    s32 i;
    for (i = 0; i < render->count; i++) {
        render->order[i] = &render->actors[(render->first + i) % g_render_data_base->count];
        copy_motion_alternate_to_primary(render->order[i]->motion);
        render->order[i]->speed = 1.0f;
    }
}

static inline f32 get_frames(Actor *actor)
{
    return MAX(actor->current->length - actor->frame - 1, 0);
}

static inline void set_range(Actor *actor)
{
    f32 frames;
    actor->first = actor->start;
    frames = MAX(actor->current->length - actor->frame - 1, 0);
    actor->last = actor->start + frames * actor->step;
}

static inline void update_nodes(void)
{
    Node *node = func_001EAB70();
    if (g_render_data_base->is_hidden)
        return;
    while (node != 0) {
        if ((node->flags & 0xA) == 0) {
            f32 height = func_002005D0(node->x, node->z);
            if (height + 0.25f * node->radius > node->y) {
                if (node->callback != 0 && node->callback(node->owner, 4, 0))
                    node->flags |= 2;
            }
        }
        node = node->next;
    }
}

static inline s32 is_responding(RenderData *render)
{
    s32 result = 0;
    s32 i;
    for (i = 0; i < render->count; i++) {
        s32 is_free = !select_character_pair_motion_response(render->order[i]);
        if (is_free)
            continue;
        result = 1;
        break;
    }
    return result;
}

static inline s32 get_mode(RenderData *r)
{
    return r->mode;
}

static inline s32 is_mode(RenderData *r)
{
    return r->mode == 4 || r->mode == 5;
}

static inline s32 is_mode2(RenderData *r)
{
    if (r->mode == 4)
        return 1;
    if (r->mode == 5)
        return 1;
    return 0;
}

static inline void check_overlap(s32 i)
{
    RenderData *render = g_render_data_base;
    Actor *actor = render->order[i];
    actor->is_done = 0;
    if (render->mode != 4 && render->mode != 5)
        return;
    if (actor->kind != 27 && actor->kind != 29 && func_001DC4C0(actor)) {
        Actor *pair[2];
        pair[0] = actor;
        pair[1] = actor->opponent;
        dispatch_character_action_callback(0, pair);
    }
}

static inline void respond(s32 i)
{
    RenderData *render = g_render_data_base;
    Actor *actor = render->order[i];
    if (render->mode != 4 && render->mode != 5)
        return;
    if (render->is_limited && render->side == actor->opponent->index)
        return;
    func_001DC810(actor);
}

static inline void copy_views(RenderData *render, Actor *actors)
{
    s32 i;
    for (i = 0; i < render->count; i++) {
        actors[i].other_view[0] = actors[i].opponent->view[0];
        actors[i].other_view[1] = actors[i].opponent->view[1];
        actors[i].view_depth = -1.0f;
    }
}

static inline Action *get_action(s32 number)
{
    return number == 0 ? 0 : &g_character_action_metadata_records[number];
}

static inline u8 get_action_kind(Actor *actor)
{
    Action *action = get_action(actor->action);
    return action != 0 ? action->kind : 0;
}

static inline void swap_views(RenderData *render, Actor *actors)
{
    s32 i;
    for (i = 0; i < render->count; i++) {
        if (get_action_kind(&actors[i]) == 106) {
            f32 x = actors[i].view[0];
            f32 y = actors[i].view[1];
            actors[i].view[0] = actors[i].other_view[0];
            actors[i].view[1] = actors[i].other_view[1];
            actors[i].other_view[0] = x;
            actors[i].other_view[1] = y;
            actors[i].view_depth = -actors[i].view_depth;
        }
    }
}

static inline void stop_animations(RenderData *render)
{
    s32 i;
    for (i = 0; i < render->count; i++) {
        Actor *actor = render->order[i];
        if (func_001C1D20(actor)) {
            reset_character_animation_request_state(actor);
            cancel_character_animation_transition(actor);
            stop_character_timed_flag_state(actor->opponent);
            release_character_animation_rpc_state_if_active(actor);
            func_001D9C50(actor, 0);
        }
    }
}

static inline void refresh(RenderData *render, Actor *actors)
{
    s32 i;
    for (i = 0; i < render->count; i++) {
        Actor *actor = &actors[i];
        actor->unknown_17F4 = 0;
        actor->unknown_17FC = 0;
        actor->unknown_1868 = 0;
        actor->unknown_17BC = 0;
        copy_character_motion_adjustment_node_vectors(actor);
        refresh_character_animation_binding_if_ready(actor);
        thunk_FUN_001E9580(actor);
    }
}

static inline s32 is_waiting(u8 *input)
{
    return *(s16 *)(input + 0x44) < 0;
}

static inline s32 is_waiting2(Actor *a)
{
    return a->input_kind < 0 ? 1 : 0;
}

static inline void update_inputs(RenderData *render, Actor *actors)
{
    s32 i;
    for (i = 0; i < render->count; i++) {
        update_character_timed_flag_state(&actors[i]);
        if (actors[i].input_kind <= -1)
            func_001AC5A0(actors[i].input);
        else
            func_001ACB70(actors[i].input);
    }
}

static inline void update_controls(RenderData *render, Actor *actors)
{
    s32 i;
    for (i = 0; i < render->count; i++) {
        if (actors[i].control >= 2)
            func_001C4140(&actors[i]);
        else
            func_001AD910(actors[i].input);
    }
}

/* Runs one step of the fight for all fighters: animations, contact, reactions, positions and input. */
void func_001C7740(void)
{
    RenderData *render = g_render_data_base;
    Actor *actors = render->actors;

    start_animations(render, actors);
    if (render->is_paused)
        return;
    choose_first(render, actors);
    set_order(render);
    initialize_character_animation_record_pair(g_render_data_base->order[0]);
    initialize_character_animation_record_pair(g_render_data_base->order[1]);
    set_range(g_render_data_base->order[0]);
    set_range(g_render_data_base->order[1]);
    update_nodes();
    func_001C4E90();
    if (render->is_stopped == 0) {
        if (!is_responding(render)) {
            check_overlap(0);
            check_overlap(1);
            respond(0);
            respond(1);
            process_character_motion_event_actions(g_render_data_base->order[0]);
            process_character_motion_event_actions(g_render_data_base->order[1]);
            find_character_motion_event_proximity(g_render_data_base->order[0]);
            find_character_motion_event_proximity(g_render_data_base->order[1]);
        }
    }
    build_character_shot_control_candidates(g_render_data_base->order[0]);
    build_character_shot_control_candidates(g_render_data_base->order[1]);
    func_001EAC50();
    func_001DEF20(g_render_data_base->order[0]);
    func_001DEF20(g_render_data_base->order[1]);
    update_character_view_projection_coordinates(g_render_data_base->order[0]);
    update_character_view_projection_coordinates(g_render_data_base->order[1]);
    copy_views(render, actors);
    swap_views(render, actors);
    stop_animations(render);
    func_001DFB50(g_render_data_base->order[0]);
    func_001DFB50(g_render_data_base->order[1]);
    refresh(render, actors);
    update_inputs(render, actors);
    update_controls(render, actors);
}
