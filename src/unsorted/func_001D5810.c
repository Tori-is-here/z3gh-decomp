#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Animator {
    Vector4 position;
    u8 unknown_010[0x524];
    void *resources;
    u8 unknown_538[0xC];
    f32 *height;
    u8 unknown_548[0xC];
    s32 character;
    u8 unknown_558[8];
    s16 *status;
    u8 unknown_564[0x94];
    s64 control;
    f32 unknown_600;
    u8 unknown_604[0x48];
    f32 scale;
    u8 unknown_650[4];
    f32 rate;
    f32 unknown_658;
    u8 unknown_65C[4];
} Animator;

typedef struct Actor {
    f32 matrix[4][4];
    Vector4 position;
    Vector4 previous;
    Vector4 center;
    Vector4 previous_center;
    Vector4 body;
    Vector4 previous_body;
    u8 unknown_00A0[0x5B0];
    Animator animator;
    u8 unknown_0CB0[0x6A0];
    s32 side;
    u8 unknown_1354[0xC];
    u8 unknown_1360[0x444];
    s32 angle;
    u8 unknown_17A8[0x3C];
    f32 unknown_17E4;
    u8 unknown_17E8[0x60];
    f32 ground;
    f32 unknown_184C;
    u8 unknown_1850[0x14];
    f32 unknown_1864;
    u8 unknown_1868[0x58];
    f32 unknown_18C0;
    u8 unknown_18C4[0x130];
    f32 unknown_19F4[5];
    u8 unknown_1A08[0x44];
    s32 is_timed;
    f32 timer;
    u8 unknown_1A54[0x1C];
    s32 sound[4];
    s32 other_sound[8];
    s32 voice[5];
    void *task;
    u8 unknown_1AB8[0x238];
    s32 unknown_1CF0;
    u8 unknown_1CF4[0x4];
    s8 *animations;
    s32 step;
    u8 unknown_1D00[0xB8];
    s32 is_transforming;
    u8 unknown_1DBC[0x23D];
    s8 is_flying;
    u8 unknown_1FFA[0x7];
    s8 unknown_2001;
    s8 unknown_2002;
    u8 unknown_2003[0xA];
    s8 unknown_200D;
    u8 unknown_200E[0x2];
    s8 is_tinted;
    u8 unknown_2011[0x1F];
} Actor;

typedef struct AudioRequest {
    u8 unknown_00[0x20];
} AudioRequest;

typedef struct Scene {
    u8 unknown_0000[0x5C4];
    AudioRequest requests[8];
    u8 unknown_06C4[0x16C];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 count;
} Scene;

typedef struct Event {
    s32 side;
    s32 flag;
    s32 time;
    s32 unknown_0C;
} Event;

typedef struct Notice {
    u8 unknown_00[0x20];
    s32 side;
    s32 kind;
    s16 character;
    u8 unknown_2A[0x16];
} Notice;

typedef struct Message {
    u8 unknown_00[0xC];
    s32 kind;
    s32 side;
    s32 value;
    u8 unknown_18[0x18];
} Message;

typedef struct Change {
    Actor *actor;
    s32 kind;
} Change;

typedef struct Query {
    Actor *actor;
    s32 unknown_04;
    s16 unknown_08;
    f32 light;
} Query;

extern Scene *g_render_data_base;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void func_0021A570(s32, Message *);
extern void func_00145710(void *);
extern void func_001AD910(void *);
extern void func_0022AA80(s32, Event *);
extern void func_002481B0(s32, Notice *);
extern void func_0024B410(Actor *);
extern void func_0024B710(s32, Change);
extern void retire_tcb_record(void *);
extern void retire_tcb_records_by_masks(s32, s32, s32);
extern void select_character_animation_variant(void *, s32);
extern s32 count_character_animation_selector_matches(s32, s32);
extern void reset_character_audio_resource_request_state(AudioRequest *);
extern void reset_character_animation_track_selection(void *);
extern f32 query_collision_height(Query *, f32, f32);
extern void save_vu_matrix_and_load_optional(const void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void apply_masked_motion_matrix_offsets(void *, s32);
extern void copy_animation_state_block_to_adjacent_backup(void *);
extern void mark_character_auxiliary_resources_active(void *);
extern void update_character_animation_state_mask(void *, s32);
extern void dispatch_character_action_callback(s32, void *);

static inline f32 get_delay(Actor *actor)
{
    if (*actor->animator.status != 0 && count_character_animation_selector_matches(0, 27) > 0)
        return 0.0f;
    return actor->animations[actor->animator.character * 20 + 0xDD] * 1000;
}

static inline void start_transformation(Actor *actor)
{
    Event event;
    Notice notice;

    select_character_animation_variant(&actor->animator, 0);
    event.side = actor->side;
    event.flag = 0;
    event.time = get_delay(actor);
    func_0022AA80(8, &event);
    notice.side = actor->side;
    notice.character = actor->animator.character;
    func_002481B0(1, &notice);
}

static inline void finish_transformation(Actor *actor)
{
    Event event;

    actor->is_timed = 0;
    actor->timer = 0.0f;
    if (actor->is_transforming != 0)
        start_transformation(actor);
    func_0024B410(actor);
    event.side = actor->side;
    event.flag = 0;
    func_0022AA80(0x33, &event);
}

static inline void stop_effect(Actor *actor)
{
    if (actor->unknown_184C < 0.0f) {
        actor->unknown_2002 = 0;
    } else {
        Message message;

        actor->unknown_184C = -1.0f;
        message.side = actor->side;
        message.value = actor->unknown_200D;
        message.kind = 2;
        func_0021A570(9, &message);
        func_00145710(actor->other_sound);
    }
    func_001AD910(actor->unknown_1360);
}

static inline void stop_tint(Actor *actor)
{
    Event event;

    actor->is_tinted = 0;
    event.side = actor->side;
    event.flag = actor->is_tinted;
    func_0022AA80(0x35, &event);
}

static inline void stop_task(Actor *actor)
{
    stop_tint(actor);
    actor->unknown_17E4 = -1.0f;
    if (actor->task != NULL) {
        retire_tcb_record(actor->task);
        actor->task = NULL;
    }
}

static inline void send_notice(Actor *actor)
{
    Notice notice;

    notice.side = actor->side;
    notice.kind = 2;
    func_002481B0(2, &notice);
}

static inline void send_change(Actor *actor)
{
    Change change;

    change.actor = actor;
    change.kind = 7;
    func_0024B710(-1, change);
}

static inline void update_height(Actor *actor, s32 is_shaded)
{
    Query query;
    Query *f = NULL;

    query.actor = actor;
    query.unknown_04 = 0;
    query.unknown_08 = -1;
    if (is_shaded)
        f = &query;
    actor->ground =
        query_collision_height(f, actor->animator.position.position.x, actor->animator.position.position.z);
}

static inline void retire_tasks(void)
{
    s32 masks[4] = {0x40000180, 0x40000280, 0x40000480, 0x40000880};
    s32 i;

    for (i = 0; i < g_render_data_base->count; i++)
        retire_tcb_records_by_masks(0x20, masks[i], 1);
}

static inline void set_matrix(Actor *actor)
{
    save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
    vu_translate(&actor->position);
    rotate_loaded_vu_matrix_pair_about_y(actor->angle);
    vu_store_transform(actor->matrix);
    vu_restore_transform();
}

static inline void set_positions(Actor *actor)
{
    apply_masked_motion_matrix_offsets(&actor->animator, -1);
    vu_copy(&actor->body, &actor->animator.position);
    actor->body.position.y += *actor->animator.height;
    vu_copy(&actor->center, &actor->animator.position);
    if (actor->is_flying == 0)
        actor->center.position.y = actor->position.position.y;
    else
        actor->center.position.y = actor->position.position.y + *actor->animator.height;
    copy_animation_state_block_to_adjacent_backup(&actor->animator);
    vu_copy(&actor->previous, &actor->position);
    vu_copy(&actor->previous_center, &actor->center);
    vu_copy(&actor->previous_body, &actor->body);
}

void func_001D5810(void)
{
    Scene *scene = g_render_data_base;
    s32 i;
    Actor *actor;
    s32 *sound;
    Vector4 saved;

    for (i = 0; i < scene->count; i++) {
        actor = &scene->actors[i];
        actor->animator.scale = 1.0f;
        actor->position.position.x = 0.0f;
        actor->position.position.y = 0.0f;
        actor->position.position.z = 0.0f;
        actor->position.position.w = 1.0f;
        actor->is_flying = 0;
        actor->unknown_2001 = 0;
        stop_effect(actor);
        stop_task(actor);
        send_notice(actor);
        if (actor->step == 42)
            finish_transformation(actor);
        send_change(actor);
        actor->unknown_1864 = -1.0f;
        sound = actor->voice;
        if (sound[1] > 0) {
            func_00145710(sound);
            sound[1] = 0;
        }
        actor->unknown_1CF0 = -1;
        reset_character_audio_resource_request_state(&g_render_data_base->requests[actor->side + 3]);
        sound = actor->sound;
        if (sound[0] >= 0) {
            func_00145710(sound);
            sound[0] = -1;
        }
        reset_character_animation_track_selection(&actor->animator);
        actor->unknown_19F4[0] = 0.5f;
        actor->unknown_19F4[1] = 0.5f;
        actor->unknown_19F4[2] = 0.0f;
        actor->unknown_19F4[3] = 0.0f;
        actor->unknown_19F4[4] = 0.0f;
        actor->unknown_18C0 = 0.0f;
        actor->animator.rate = 1.0f;
        actor->animator.unknown_658 = 0.0f;
        vu_copy(&saved, &actor->animator.position);
        vu_copy(&actor->animator.position, &actor->position);
        update_height(actor, 0);
        vu_copy(&actor->animator.position, &saved);
        actor->position.position.y = actor->ground;
        set_matrix(actor);
        set_positions(actor);
        mark_character_auxiliary_resources_active(actor->animator.resources);
        update_character_animation_state_mask(&actor->animator, -1);
        actor->animator.control = 0x42;
        actor->animator.unknown_600 = 0.0f;
    }
    dispatch_character_action_callback(7, NULL);
    retire_tcb_records_by_masks(0x20, 0x40000010, 1);
    retire_tasks();
}
