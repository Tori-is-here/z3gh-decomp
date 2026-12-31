#include "m2c_prelude.h"

typedef struct Actor Actor;

struct Actor {
    u8 unknown_0000[0xC9C];
    f32 rate;
    u8 unknown_0CA0[0xC];
    s16 state;
    u8 unknown_0CAE[4];
    u16 state_mask;
    s16 animation;
    u8 unknown_0CB6[7];
    s8 unknown_0CBD;
    u8 unknown_0CBE[0x692];
    s32 side;
    Actor *partner;
    u8 unknown_1358[0x4EB];
    s8 unknown_1843;
    f32 unknown_1844;
    u8 unknown_1848[0x204];
    s32 is_timed;
    f32 timer;
    f32 previous_timer;
    u8 unknown_1A58[0x5A0];
    s8 unknown_1FF8;
    u8 unknown_1FF9[0xB];
    s8 unknown_2004;
    u8 unknown_2005[0x2B];
};

typedef struct RenderData {
    u8 unknown_0000[0x7E2];
    s16 unknown_07E2;
    u8 unknown_07E4[0x4C];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 count;
    u8 unknown_891C[0x14];
    f32 speed;
    u8 unknown_8934[4];
    s32 mode;
    u8 unknown_893C[0x1B1];
    s8 is_finished;
} RenderData;

typedef struct Panel {
    u8 unknown_00[0xF4];
    f32 timer;
} Panel;

extern RenderData *g_render_data_base;
extern void func_001D6800(Actor *);
extern Panel *func_0021EC70(s32);
extern void func_0024B490(Actor *);
extern void func_001EA470(s32, s32, u32, s32 *, f32, f32);

static inline void release_actor(Actor *actor)
{
    RenderData *data = g_render_data_base;
    s32 i;

    if (data->mode == 4) {
        for (i = 0; i < data->count; i++) {
            if (data->actors[i].unknown_1FF8 != -1)
                data->actors[i].unknown_1FF8 = 2;
            if (data->actors[i].state == 15 && data->actors[i].animation == 0)
                data->actors[i].state_mask = 0;
        }
    }
    actor->unknown_1843 = -1;
    actor->unknown_1844 = 0.0f;
}

static inline void update_timer(Actor *actor, RenderData *data)
{
    Panel *panel;
    f32 speed = data->speed;

    actor->previous_timer = actor->timer;
    actor->timer -= speed;
    actor->timer = actor->timer > 0.0f ? actor->timer : 0.0f;
    panel = func_0021EC70(actor->side);
    panel->timer = actor->timer;
    if ((s32)actor->previous_timer / 60 > (s32)actor->timer / 60)
        func_001EA470(actor->side + 2, 0x34, 0, 0, 0.0f, 1.0f);
}

void func_001E2BE0(Actor *actor)
{
    RenderData *data = g_render_data_base;

    if (actor->is_timed == 0)
        return;
    func_001D6800(actor);
    if (data->is_finished != 0)
        return;
    if (data->mode != 4)
        return;
    if (actor->unknown_1FF8 != 2)
        return;
    if (actor->timer <= 0.0f)
        return;
    update_timer(actor, data);
    if (actor->timer <= 0.0f) {
        release_actor(actor);
        release_actor(actor->partner);
        func_0024B490(actor);
        actor->unknown_1FF8 = 0;
        actor->rate = 0.0f;
        actor->unknown_2004 = 0;
        actor->unknown_0CBD = 1;
        if (data->unknown_07E2 != 3)
            data->is_finished = 1;
    }
}
