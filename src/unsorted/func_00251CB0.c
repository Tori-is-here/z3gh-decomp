#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Rig { u8 unknown_000[0x660]; f32 position[4]; } Rig;
typedef struct Actor { u8 unknown_0000[0x1350]; s32 side; Rig *rig; } Actor;
typedef struct Settings { u8 unknown_00[0x28]; f32 speed; u8 unknown_2C[4]; s16 effect; u8 unknown_32[4]; s16 variant; } Settings;
typedef struct Shot {
    s32 state;
    s16 flags;
    s16 unknown_06;
    Actor *owner;
    Settings *settings;
    u8 unknown_10[0x10];
    f32 position[4];
    f32 velocity[4];
    u8 unknown_40[0x14];
    void *trail;
    void *effect;
} Shot;
typedef struct Render { u8 unknown_0000[0x8930]; f32 speed; } Render;
extern Render *g_render_data_base;
extern s8 D_00428074;
extern void set_record_word_0x38_to_minus_one(void *);
extern void *func_0020D630(s32, s32, s32);
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern f32 normalize_vector3_in_place(f32 *);
extern void scale_vector4(f32, f32 *, const f32 *);
static inline f32 get_speed(void)
{
    if (g_render_data_base != 0)
        return g_render_data_base->speed;
    return D_00428074 != 3 ? 1.0f : 1.2f;
}
void func_00251CB0(Shot *shot)
{
    Settings *settings;
    s32 side;
    Actor *owner;
    f32 target[4];
    void *root;

    owner = shot->owner;
    settings = shot->settings;
    side = owner->side;
    shot->state = 0;
    shot->flags &= ~0x1000;
    if (shot->trail != 0) {
        set_record_word_0x38_to_minus_one(shot->trail);
        shot->trail = 0;
    }
    if (shot->effect != 0) {
        set_record_word_0x38_to_minus_one(shot->effect);
        shot->effect = 0;
    }
    root = func_0020D630(side, settings->effect, settings->variant);
    shot->trail = create_ordered_resource_record_with_children(root, side != 0 ? 0x04000020 : 0x04000010, 0);
    vu_copy(target, owner->rig->position);
    vu_subtract(shot->velocity, target, shot->position);
    normalize_vector3_in_place(shot->velocity);
    scale_vector4(settings->speed * get_speed(), shot->velocity, shot->velocity);
}
