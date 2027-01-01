#include "m2c_prelude.h"

typedef struct Entries {
    u8 unknown_00[0xC];
    s8 models[10];
    s8 durations[10];
} Entries;

typedef struct Models {
    u8 unknown_00[0x1C];
    s32 *records;
} Models;

typedef struct Player {
    u8 unknown_00[8];
    s32 time;
} Player;

typedef struct Screen {
    u8 unknown_00[0x30];
    Entries entries;
} Screen;

typedef struct Scene {
    u8 unknown_000[0x34];
    Models *models;
    u8 unknown_038[8];
    Screen *screen;
    u8 unknown_044[0x248];
    Player player;
} Scene;

extern f32 D_0042803C;
extern Scene *D_00428554;
extern f32 D_004960D0[];
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
extern void prepare_and_render_timeline_record(s32, f32);

static inline void play_sound(s32 channel, s32 number)
{
    func_00145200(channel, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(channel, 0, number, 0);
}

/* Plays the parts of a screen one after another. Each part has its model and its duration; the time
 * since the part's start drives its animation, and a sound plays ten steps after the start. */
void func_00305B90(void)
{
    Models *models;
    Player *player;
    s32 start;
    s32 i;
    Entries *entries;
    Scene *scene;

    scene = D_00428554;
    /* The brackets keep the match independent of the folder it is built in. */
    models = ((((((scene->models))))));
    entries = &scene->screen->entries;
    start = 0;
    player = &scene->player;

    for (i = 0; i < 10; i++) {
        if (entries->models[i] < 0)
            break;
        prepare_and_render_timeline_record(models->records[entries->models[i]],
                                           D_0042803C * (player->time - start));
        if (D_0042803C * (player->time - start) == 10.0f)
            play_sound(1, 8);
        start += entries->durations[i];
    }
}
