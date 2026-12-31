#include "m2c_prelude.h"

typedef struct Query {
    u8 unknown_00[0x10];
    f32 position[4];
    s32 kind;
    s32 flags;
    u8 unknown_28[8];
    s32 options;
    s32 owner;
    s32 mode;
    s32 unknown_3C;
    f32 unknown_40;
    f32 scale;
    f32 unknown_48;
    f32 height;
} Query;

typedef struct Arguments {
    f32 z, y, x;
    f32 scale;
    s32 options;
    s32 mode;
    s32 owner;
} Arguments;

typedef struct Command {
    u8 unknown_00[0x2C];
    Arguments *arguments;
} Command;

typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 slot;
} Actor;

typedef struct Scene {
    u8 unknown_0000[0x81C];
    s32 owner;
    u8 unknown_0820[0x8154];
    Actor *actors[2];
} Scene;

extern Scene *g_render_data_base;
extern f32 D_00469C88[];
extern s32 get_character_slot_word_0x270c(s32);
extern s32 get_collision_mode_dependent_scene_value(void);
extern f32 query_collision_height(f32, f32, void *);
extern void func_001AA3A0(s32, Query *);

/* Script command: starts an effect at a height above the ground. */
s32 func_001CDE70(void *script, Command *command)
{
    Query query;
    f32 height;
    Scene *scene = g_render_data_base;
    Arguments *arguments = command->arguments;
    f32 z = arguments->z;
    s32 owner = arguments->owner;
    f32 y = arguments->y;
    s32 options = arguments->options;
    f32 x = arguments->x;
    s32 mode = arguments->mode;
    f32 scale = arguments->scale;

    switch (owner) {
    case 0:
    case 1:
        query.owner = get_character_slot_word_0x270c(scene->actors[owner]->slot);
        break;
    case 3:
        query.owner = scene->owner;
        break;
    case 2:
        query.owner = get_collision_mode_dependent_scene_value();
        break;
    }
    height = 0.0f;
    query.kind = 1;
    query.flags = 7;
    query.options = options;
    query.mode = mode;
    query.unknown_3C = 0;
    query.scale = scale;
    if (options & 8)
        height = D_00469C88[0];
    query.height = height;
    if (!(options & 0x1000000))
        y += query_collision_height(x, z, 0);
    query.position[0] = x;
    query.position[1] = y;
    query.position[2] = z;
    query.position[3] = 1.0f;
    func_001AA3A0(1, &query);
    return 1;
}
