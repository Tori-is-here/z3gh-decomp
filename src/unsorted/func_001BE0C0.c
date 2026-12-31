#include "m2c_prelude.h"
typedef struct Ground { u8 unknown_00[0xC]; f32 height; } Ground;
typedef struct Actor {
    u8 unknown_0000[0x44];
    f32 height;
    u8 unknown_0048[0xB6C];
    Ground *ground;
    u8 unknown_0BB8[0xAC];
    s32 is_animation_done;
    u8 unknown_0C68[0x4A];
    u16 animation_flags;
    s16 is_first_action;
    s16 action_frame;
    f32 remaining_frames;
    u8 unknown_0CBC[0x694];
    u8 unknown_1350[0x10];
    u8 unknown_1360[0x44];
    s16 pad;
    u8 unknown_13A6[0x4A2];
    f32 ground_offset;
    u8 unknown_184C[0x1C];
    s32 transform_flags;
    u8 unknown_186C[0x78D];
    s8 snaps_to_ground;
    s8 unknown_1FFA;
    s8 unknown_1FFB;
    u8 unknown_1FFC[8];
    s8 unknown_2004;
    s8 unknown_2005;
    s8 unknown_2006;
} Actor;
extern void advance_character_frame_state_with_unit_scale(Actor *, s32);
extern s32 select_character_render_action_callback(Actor *);
extern s32 select_character_render_callback_from_animation_state(Actor *);
extern void set_character_animation_transform(Actor *);
extern void record_character_animation_status_event(s32, Actor *);
extern void func_001AD910(void *);
extern void (*const D_0041FAD0[])(Actor *);
static inline void update_transform_flags(Actor *actor)
{
    actor->transform_flags = 1;
    if (actor->snaps_to_ground != 0 && actor->height - actor->ground->height - actor->ground_offset <= 0.0f) {
        actor->snaps_to_ground = 0;
        actor->transform_flags |= 8;
    }
}
static inline s32 is_first(s32 action)
{
    return action == 0 ? 1 : 0;
}
static inline void start_action(Actor *actor, s32 action)
{
    if (is_first(action))
        actor->is_first_action = 1;
    else
        actor->is_first_action = 0;
    actor->unknown_2004 = 1;
    actor->unknown_1FFB = 1;
    if (action != 15)
        actor->action_frame = 0;
    actor->unknown_2006 = 0;
    D_0041FAD0[action](actor);
}
void func_001BE0C0(Actor *actor)
{
    s32 action;

    advance_character_frame_state_with_unit_scale(actor, 0);
    if (actor->pad > -1)
        action = select_character_render_action_callback(actor);
    else
        action = select_character_render_callback_from_animation_state(actor);
    if (!(actor->animation_flags & 1))
        return;
    if (actor->is_animation_done != 0 || action == 1 || (actor->remaining_frames <= 6.0f && (u32)(action - 7) <= 1)) {
        update_transform_flags(actor);
        set_character_animation_transform(actor);
        start_action(actor, action);
        record_character_animation_status_event(1, actor);
        func_001AD910(actor->unknown_1360);
    }
}
