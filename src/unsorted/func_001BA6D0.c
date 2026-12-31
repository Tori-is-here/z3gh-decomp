#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Actor {
    u8 unknown_0000[0xF0];
    f32 target_position[4];
    f32 start_position[4];
    u8 unknown_0110[0x540];
    f32 position[4];
    u8 unknown_0660[0x510];
    s32 animation;
    u8 unknown_0B74[0x130];
    f32 animation_speed;
    f32 animation_time;
    s16 state;
    s16 previous_state;
    s16 repeat_count;
    u16 state_mask;
    s16 is_first_action;
    s16 action_frame;
    f32 state_time;
    s8 unknown_0CBC;
    s8 unknown_0CBD;
    u8 unknown_0CBE[0x6A2];
    u8 unknown_1360[0x4C0];
    s16 unknown_1820;
    u8 unknown_1822[0xE];
    f32 duration;
    u8 unknown_1834[0xC];
    s8 direction;
    u8 unknown_1841[0x27];
    s32 transform_flags;
    u8 unknown_186C[0x78F];
    s8 unknown_1FFB;
    s8 unknown_1FFC;
    s8 unknown_1FFD;
    u8 unknown_1FFE[5];
    s8 unknown_2003;
    u8 unknown_2004[0xC];
    s8 unknown_2010;
    s8 unknown_2011;
} Actor;
extern void reset_character_animation_action_state(Actor *);
extern void set_character_animation_transform(Actor *);
extern f32 distance_between_xyz_points(const f32 *, const f32 *);
extern void update_character_meta_control_target(Actor *);
extern void func_001AD910(void *);
static inline void set_state(Actor *actor, s32 state)
{
    actor->previous_state = actor->state;
    actor->state = state;
    if (actor->previous_state == actor->state)
        actor->repeat_count++;
    else
        actor->repeat_count = 0;
}
static inline void update_state_mask(Actor *actor)
{
    switch (actor->state) {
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
    if (actor->unknown_2010 != 0)
        actor->state_mask |= 0x8000;
    if (actor->unknown_2011 != 0)
        actor->state_mask |= 0x4000;
}
void func_001BA6D0(Actor *actor)
{
    f32 distance;

    set_state(actor, 22);
    update_state_mask(actor);
    actor->animation = actor->direction + 0x9A;
    reset_character_animation_action_state(actor);
    actor->transform_flags = 3;
    set_character_animation_transform(actor);
    distance = distance_between_xyz_points(actor->position, actor->start_position);
    actor->duration = 1.0f + distance / 3.0f;
    vu_copy(actor->target_position, actor->position);
    actor->animation_speed = 1.0f;
    actor->animation_time = 0.0f;
    actor->state_time = 0.0f;
    actor->unknown_1FFB = 0;
    actor->unknown_2003 = 0;
    actor->unknown_1FFD = 1;
    actor->unknown_1820 = 0;
    actor->is_first_action = 0;
    actor->unknown_0CBD = 0;
    update_character_meta_control_target(actor);
    func_001AD910(actor->unknown_1360);
}
