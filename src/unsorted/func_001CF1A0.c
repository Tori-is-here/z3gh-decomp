#include "m2c_prelude.h"

typedef struct Row {
    s8 seconds;
    u8 unknown_01[19];
} Row;

typedef struct Motion {
    u8 unknown_00[0x2C];
    s32 frame;
} Motion;

typedef struct Actor {
    u8 unknown_0000[0xBA4];
    s32 slot;
    u8 unknown_0BA8[8];
    s16 *selectors;
    u8 unknown_0BB4[0xC20];
    f32 wait;
    u8 unknown_17D8[0x51C];
    Motion *motion;
    u8 *table;
} Actor;

typedef struct Scene {
    u8 unknown_0000[0x8974];
    Actor *actors[2];
} Scene;

typedef struct Command {
    u8 unknown_00[0x2C];
    s32 *arguments;
} Command;

extern Scene *g_render_data_base;
extern s32 count_character_animation_selector_matches(s32, s32);

static inline f32 get_default_wait(Actor *actor)
{
    if (actor->selectors[0] != 0 && count_character_animation_selector_matches(0, 0x1B) > 0)
        return 0.0f;
    return ((Row *)(actor->table + 0xDD))[actor->slot].seconds * 1000;
}

static inline f32 get_wait(Actor *actor)
{
    s32 frames = actor->motion->frame;
    if (frames != -1)
        return frames;
    else
        return get_default_wait(actor);
}

/* Script command: sets how long a character waits. */
s32 func_001CF1A0(void *script, Command *command)
{
    Actor *actor = g_render_data_base->actors[command->arguments[0]];

    actor->wait = get_wait(actor);
    return 1;
}
