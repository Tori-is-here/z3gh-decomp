#include "m2c_prelude.h"

typedef struct Key {
    u8 unknown_00[0x30];
    s32 position;
    s32 rotation;
    s32 scale;
    u8 unknown_3C[4];
} Key;
typedef struct Animation {
    u8 unknown_00[8];
    s32 length;
    u8 unknown_0C[4];
} Animation;
typedef struct AnimationBank {
    u8 unknown_00[0x14];
    Animation *animations;
} AnimationBank;
typedef struct Playback {
    s32 animation;
    s32 unknown_04;
    f32 time;
    f32 previous_time;
    Key *keys;
} Playback;
typedef struct Model {
    u8 unknown_000[0x418];
    s32 node_count;
    Playback playback;
    u8 unknown_430[0x3C];
    AnimationBank *banks[1];
} Model;
typedef struct Player {
    u8 unknown_00[8];
    Model *model;
    s32 unknown_0C;
    f32 time;
    s32 animation;
    u8 unknown_18[8];
    s32 started;
    void (*callback)();
} Player;
typedef struct Task {
    u8 unknown_00[0x30];
    Player player;
} Task;
extern f32 D_004D27E4[];
extern s32 g_script_vm_action_word_00428328;
extern void apply_render_parameter_pair_if_second_nonzero(Model *, f32, f32);

static inline void select_animation(Model *model, s32 animation)
{
    Playback *playback = &model->playback;
    s32 i;

    if (playback->animation != animation) {
        for (i = 0; i < model->node_count; i++) {
            playback->keys[i].position = -1;
            playback->keys[i].rotation = -1;
            playback->keys[i].scale = -1;
        }
        playback->previous_time = -1.0f;
    }
    playback->animation = animation;
}

void func_0024C470(Task *task)
{
    f32 step = D_004D27E4[0];
    Player *player;
    Model *model;
    s32 animation;
    s32 bank;
    AnimationBank *animations;

    if (step < 0.0f)
        return;
    player = &task->player;
    if (player->started != g_script_vm_action_word_00428328) {
        player->started = g_script_vm_action_word_00428328;
        player->time = 0.0f;
        if (player->callback != 0)
            player->callback();
    }
    select_animation(player->model, player->animation);
    player->model->playback.time = player->time;
    apply_render_parameter_pair_if_second_nonzero(player->model, 0.0f, 1.0f);
    player->time += step;
    model = player->model;
    animation = player->animation;
    bank = (animation >> 16) - 1;
    if (!(player->time < model->banks[bank]->animations[animation & 0xFFFF].length)) {
        player->time = 0.0f;
        if (player->callback != 0)
            player->callback(task);
    }
}
