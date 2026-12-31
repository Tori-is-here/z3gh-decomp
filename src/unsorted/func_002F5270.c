#include "m2c_prelude.h"

typedef struct Character {
    u8 unknown_0000[0xB70];
    s32 motion;
    u8 unknown_0B74[0x130];
    f32 unknown_0CA4;
    f32 unknown_0CA8;
    u8 unknown_0CAC[8];
    s16 unknown_0CB4;
    s16 unknown_0CB6;
    u8 unknown_0CB8[0x1378];
} Character;

typedef struct Scene {
    u8 unknown_0000[0x830];
    Character characters[1];
} Scene;

typedef struct Step {
    s8 flags;
    s8 character;
    s8 unknown_02;
    s8 unknown_03;
    void (*callback)(void);
} Step;

typedef struct Info {
    u8 unknown_00[8];
    s16 motions[2];
} Info;

typedef struct Work {
    u8 unknown_00[0x14];
    Info *info;
    Step *step;
    u8 unknown_1C[4];
    s32 number;
    u8 unknown_24[0x24];
    s32 finished;
} Work;

extern Work *D_00428538;
extern Scene *g_render_data_base;
extern void dispatch_character_state_action(Character *, s32);

static inline s32 is_running(Step *step)
{
    s32 last = step->flags & 4;

    return !(last != 0);
}

static inline void start_motion(Work *work)
{
    s32 motion = work->info->motions[work->step->character];
    Character *character = &g_render_data_base->characters[work->step->character];

    motion += 0x2D8;
    if (character->motion != motion) {
        character->unknown_0CB4 = 1;
        character->motion = motion;
        character->unknown_0CB6 = 1;
        dispatch_character_state_action(character, 15);
        character->unknown_0CA4 = 0.1f;
        character->unknown_0CA8 = 0.05f;
    }
}

void func_002F5270(void)
{
    Work *work = D_00428538;

    while (is_running(work->step)) {
        if ((work->step->flags & 2) && work->step->unknown_03 < 0)
            start_motion(work);
        work->number++;
        if (work->step->flags & 1)
            work->finished++;
        work->step++;
        if (work->step->callback != 0)
            work->step->callback();
    }
}
