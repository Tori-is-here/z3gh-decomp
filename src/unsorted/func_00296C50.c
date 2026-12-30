#include "m2c_prelude.h"

typedef struct Joint { u8 unknown_00[0x30]; s32 x, y, z, unknown_3C; } Joint;
typedef struct Player { s32 key; u8 unknown_04[8]; f32 time; Joint *joints; } Player;
typedef struct Length { s32 unknown_00[2]; s32 frames; s32 unknown_0C; } Length;
typedef struct Bank { u8 unknown_00[0x14]; Length *lengths; } Bank;
typedef struct Model { u8 unknown_000[0x418]; s32 count; Player player; u8 unknown_430[0x3C]; Bank *banks[1]; } Model;
typedef struct Actor { u8 unknown_00[0x40]; const char *name; u8 unknown_44[0xC]; } Actor;
typedef struct Motion { s32 key; f32 length; s32 time; s32 unknown_0C; } Motion;
typedef struct State { u8 unknown_000[0x334]; Model *models[8]; Motion motions[13]; u8 unknown_424[0xC]; Actor actors[72]; s32 loaded; } State;
extern State *g_mode_reset_word_00428454;
extern s32 strcmp_00128290(const char *, const char *);
static inline s32 find_actor(const char *name)
{
    Actor *actor = g_mode_reset_word_00428454->actors;
    s32 i;

    for (i = 0; i < 72; i++, actor++) {
        if (actor->name && strcmp_00128290(actor->name, name) == 0)
            return i;
    }
    return -1;
}
static inline void start_motion(Model *model, s32 key)
{
    Player *player = &model->player;
    s32 i;

    if (player->key != key) {
        for (i = 0; i < model->count; i++) {
            player->joints[i].x = -1;
            player->joints[i].y = -1;
            player->joints[i].z = -1;
        }
        player->time = -1.0f;
    }
    player->key = key;
}
static inline s32 motion_frames(Model *model, s32 key)
{
    s32 bank = (key >> 16) - 1;
    s32 number = key & 0xFFFF;

    return model->banks[bank]->lengths[number].frames;
}
s32 func_00296C50(const char *name, s32 number)
{
    s32 slot;
    s32 index;
    s32 key;
    Model *model;
    Motion *motion;
    State *state;

    if (!g_mode_reset_word_00428454->loaded)
        return -1;
    slot = find_actor(name);
    if (slot >= 64)
        index = slot - 64;
    else
        index = -1;
    if (index == -1)
        return -1;
    key = number | 0x10000;
    state = g_mode_reset_word_00428454;
    motion = &state->motions[index + 5];
    model = state->models[index];
    motion->key = key;
    motion->length = motion_frames(model, key);
    motion->time = 0;
    start_motion(model, key);
    return index;
}
