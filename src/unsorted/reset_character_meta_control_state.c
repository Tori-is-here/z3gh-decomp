#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0xC9C];
    f32 speed;
    u8 unknown_0CA0[0x6B0];
    s32 number;
    struct Actor *opponent;
    u8 unknown_1358[0xCD8];
} Actor;

typedef struct Scene {
    u8 unknown_0000[0x830];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 count;
    u8 unknown_891C[0x1D1];
    s8 unknown_8AED;
    u8 unknown_8AEE[4];
    s8 is_controlled;
    s8 controller;
} Scene;

extern Scene *g_render_data_base;

static inline void clear_control(Scene *scene)
{
    scene->is_controlled = 0;
    scene->controller = -1;
    scene->unknown_8AED = 0;
}

/* Ends the control that one character has over the speed of the others. */
void reset_character_meta_control_state(Actor *actor)
{
    Scene *scene = g_render_data_base;
    s32 i;

    if (scene->is_controlled == 0)
        return;
    if (actor != 0)
        goto end_one;
    clear_control(scene);
    for (i = 0; i < scene->count; i++)
        scene->actors[i].speed = 1.0f;
    return;
end_one:
    if (scene->controller == actor->opponent->number) {
        clear_control(scene);
        actor->opponent->speed = 1.0f;
    }
}
