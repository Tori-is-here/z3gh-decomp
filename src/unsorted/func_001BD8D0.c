#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Slot {
    s16 direction;
    s16 time;
} Slot;
typedef struct Control {
    u8 unknown_000[0x44];
    s16 state;
    u8 unknown_046[0x1A];
    s32 slot;
    u8 unknown_064[0x100];
    Slot slots[8];
} Control;
typedef struct Character {
    u8 unknown_00[0x50];
    s32 number;
} Character;
typedef struct Ground {
    u8 unknown_00[0xC];
    f32 height;
} Ground;
typedef struct Actor {
    u8 unknown_0000[0x40];
    f32 position[4];
    u8 unknown_0050[0x80];
    f32 velocity[4];
    u8 unknown_00E0[0xA84];
    f32 speed;
    u8 unknown_0B68[0x18];
    Character *character;
    u8 unknown_0B84[0x30];
    Ground *ground;
    u8 unknown_0BB8[0xE4];
    f32 time_scale;
    u8 unknown_0CA0[0x6C0];
    Control control;
    u8 unknown_14E4[0x2D8];
    f32 unknown_17BC;
    u8 unknown_17C0[0x88];
    f32 floor;
    u8 unknown_184C[0x7AD];
    s8 is_floating;
} Actor;
typedef struct Data {
    u8 unknown_0000[0x8930];
    f32 time_step;
} Data;
extern Data *g_render_data_base;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern f32 D_00420804[];
extern void func_001C47C0(void *, f32 *);
extern f32 measure_maximum_context_planar_distance(void *);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void func_0013BF10(f32);
extern f32 normalize_vector3_in_place(void *);
extern void build_half_angle_quaternion(f32 *, const f32 *, const f32 *);
extern void func_00142D30(f32 *, f32 *, f32 *, s32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, const f32 *);
extern void apply_character_animation_constraint_transform(void *, s32);
extern void update_character_contact_query_state(void *, s32);
static inline void rotate(f32 *a, f32 *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(dst)
    }
}
static inline f32 get_radians(f32 degrees)
{
    return degrees * 2.0f * 3.1415927f / 360.0f;
}
void func_001BD8D0(Actor *actor)
{
    f32 step = g_render_data_base->time_step * actor->time_scale;
    f32 speed;
    Control *control;

    func_001C47C0(actor, actor->velocity);
    actor->velocity[1] = 0.0f;
    speed = actor->speed;
    if (speed == 0.0f)
        speed = 1.5f;
    if (actor->character->number == 105)
        speed *= D_00420804[0];
    if (!(measure_maximum_context_planar_distance(0) < 15.0f) && (control = &actor->control)->state > -1 &&
        control->slots[control->slot].direction != 0) {
        f32 rotation[4];
        s16 time;
        f32 amount;
        f32 direction[4];
        f32 forward[4] = {0.0f, 0.0f, 1.0f, 1.0f};

        push_vu_register_state(g_mode_vu_render_state_context_003A7000);
        time = control->slots[control->slot].time;
        amount = 1.0f < time / 30.0f ? 1.0f : time / 30.0f;
        if (control->slots[control->slot].direction == -1)
            func_0013BF10(get_radians(amount * 30.0f));
        else if (actor->position[1] - actor->ground->height - actor->floor > 0.0f)
            func_0013BF10(get_radians(-30.0f * amount));
        rotate(forward, direction);
        pop_vu_register_states(1);
        normalize_vector3_in_place(actor->velocity);
        build_half_angle_quaternion(rotation, forward, actor->velocity);
        func_00142D30(actor->velocity, direction, rotation, 0);
    }
    actor->velocity[0] *= 0.4f;
    actor->velocity[2] *= 0.4f;
    scale_normalize_xyz_copy_and_return_length(speed * step, actor->velocity, actor->velocity);
    vu_subtract(actor->position, actor->position, actor->velocity);
    apply_character_animation_constraint_transform(actor, -1);
    update_character_contact_query_state(actor, 0);
    if (!actor->is_floating)
        actor->position[1] = actor->floor;
    actor->unknown_17BC = 0.1f;
}
