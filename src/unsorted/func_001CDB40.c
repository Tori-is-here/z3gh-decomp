#include "m2c_prelude.h"

static inline s32 get_column(s32 index)
{
    s32 column = index / 2;

    return column;
}

typedef struct Actor {
    u8 unknown_000[0x650];
    f32 points[3][4];
} Actor;
typedef struct Render {
    u8 unknown_0000[0x8974];
    Actor *actors[2];
} Render;
typedef struct Setup {
    s32 kind;
    u8 unknown_04[0xC];
    f32 *targets[2];
    u8 unknown_18[0x18];
} Setup;
typedef struct Command {
    u8 unknown_00[0x2C];
    s32 *arguments;
} Command;
extern Render *g_render_data_base;
extern void *memset(void *, s32, u32);
extern void dispatch_character_light_scene_callback(s32, s32, const void *);

static inline f32 *get_point(Render *render, s32 index, s32 point)
{
    s32 column = get_column(index);
    s32 side = index % 2;
    Actor *actor;
    f32 (*points)[4];

    actor = render->actors[side];
    actor += column;
    points = actor->points;
    points += point;
    return *points;
}

s32 func_001CDB40(void *unused, Command *command)
{
    s32 *arguments = command->arguments;
    s32 second_point = arguments[0];
    s32 second = arguments[1];
    s32 first_point = arguments[2];
    s32 first = arguments[3];
    Render *render = g_render_data_base;
    Setup setup;

    memset(&setup, 0, sizeof(setup));
    setup.kind = 1;
    {
        f32 **targets = setup.targets;

        if (first >= 0)
            targets[0] = get_point(render, first, first_point);
        if (second >= 0)
            targets[1] = get_point(render, second, second_point);
    }
    dispatch_character_light_scene_callback(0, 0, &setup);
    return 1;
}
