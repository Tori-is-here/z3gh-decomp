#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vector;

typedef struct Actor {
    u8 unknown_0000[0x60];
    Vector position;
    u8 unknown_0070[0x60];
    Vector velocity;
    u8 unknown_00E0[0xA90];
    s32 motion;
    u8 unknown_0B74[0x130];
    f32 speed;
    f32 time;
    s16 state;
    s16 previous_state;
    s16 repeats;
    u16 state_mask;
    s16 animation;
    u8 unknown_0CB6[2];
    f32 blend;
    u8 unknown_0CBC;
    s8 unknown_0CBD;
    u8 unknown_0CBE[0x6A2];
    u8 query[0x444];
    s32 angle;
    u8 unknown_17A8[0x6C];
    f32 vertical_speed;
    f32 horizontal_speed;
    f32 base_height;
    s16 is_jumping;
    s16 jump_kind;
    u8 unknown_1824[0x24];
    f32 ground;
    u8 unknown_184C[0x1C];
    s32 transform;
    u8 unknown_186C[0x78C];
    s8 unknown_1FF8;
    u8 unknown_1FF9[4];
    s8 unknown_1FFD;
    u8 unknown_1FFE[5];
    s8 unknown_2003;
    u8 unknown_2004[0xC];
    s8 is_charged;
    s8 is_guarding;
} Actor;

extern const s32 D_0041FD80[];
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void reset_character_animation_action_state(Actor *);
extern void func_001C47C0(Actor *, Vector *);
extern void save_vu_matrix_and_load_optional(void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, Vector *, Vector *);
extern void set_character_animation_transform(Actor *);
extern void update_character_meta_control_target(Actor *);
extern void func_001AD910(void *);

static inline void set_state_mask(Actor *actor, s32 state)
{
    if (state == -1)
        state = actor->state;
    switch (state) {
    case 0:
        actor->state_mask = 1;
        break;
    case 1:
        actor->state_mask = 2;
        break;
    case 4:
        actor->state_mask = 4;
        break;
    case 5:
        actor->state_mask = 8;
        break;
    case 6:
        actor->state_mask = 0x10;
        break;
    case 7:
    case 8:
        actor->state_mask = 0x20;
        break;
    case 9:
        actor->state_mask = 0x40;
        break;
    case 11:
        actor->state_mask = 0x80;
        break;
    default:
        actor->state_mask = 0;
        break;
    }
}

static inline void set_direction(Actor *actor)
{
    if (actor->animation == 0) {
        func_001C47C0(actor, &actor->velocity);
        vu_negate(&actor->velocity, &actor->velocity);
        if (actor->previous_state == 16) {
            actor->vertical_speed *= 1.05f;
            actor->horizontal_speed *= 0.95f;
        }
    } else {
        Vector direction = {0.0f, 0.0f, -1.0f, 1.0f};

        save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
        rotate_loaded_vu_matrix_pair_about_y(actor->angle);
        vu_transform_direction(&direction, &direction);
        vu_restore_transform();
        actor->velocity.x = direction.x;
        actor->velocity.z = direction.z;
    }
}

static inline void set_velocity(Actor *actor)
{
    Vector velocity;

    vu_copy(&velocity, &actor->velocity);
    velocity.y = 0.0f;
    scale_normalize_xyz_copy_and_return_length(actor->horizontal_speed, &velocity, &velocity);
    actor->velocity.x = velocity.x;
    actor->velocity.z = velocity.z;
    actor->velocity.y = actor->vertical_speed;
}

void func_001BC630(Actor *actor)
{
    actor->motion = D_0041FD80[actor->jump_kind];
    reset_character_animation_action_state(actor);
    actor->previous_state = actor->state;
    actor->state = 16;
    if (actor->previous_state == actor->state)
        actor->repeats++;
    else
        actor->repeats = 0;
    set_state_mask(actor, -1);
    if (actor->is_charged)
        actor->state_mask |= 0x8000;
    if (actor->is_guarding)
        actor->state_mask |= 0x4000;
    set_direction(actor);
    set_velocity(actor);
    if (actor->is_jumping == 0) {
        actor->is_jumping = 1;
        actor->base_height = actor->position.y;
    }
    if (actor->unknown_1FF8 == -1)
        actor->base_height = actor->ground;
    actor->transform = 3;
    set_character_animation_transform(actor);
    actor->speed = 1.0f;
    actor->time = 0.0f;
    actor->blend = 0.0f;
    actor->unknown_2003 = 0;
    actor->unknown_1FFD = 1;
    actor->unknown_0CBD = 0;
    update_character_meta_control_target(actor);
    func_001AD910(actor->query);
}
