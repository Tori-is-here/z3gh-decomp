#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0x1354];
    struct Actor *opponent;
    u8 unknown_1358[0xCD8];
} Actor;

typedef struct Scene {
    u8 unknown_0000[0x7E0];
    s16 requested_count;
    s16 mode;
    u8 unknown_07E4[0x4];
    s16 requested_stage;
    u8 unknown_07EA[0x2];
    s32 initial_value;
    s32 unknown_07F0;
    u8 unknown_07F4[0x4];
    s16 match_type;
    u8 unknown_07FA[0x36];
    Actor actors[2];
    u8 unknown_4890[0x4058];
    u8 unknown_88E8[0x30];
    s32 count;
    u8 unknown_891C[0x10];
    s32 is_paused;
    f32 speed;
    f32 base_speed;
    s32 phase;
    s32 unknown_893C;
    s32 unknown_8940;
    s32 unknown_8944;
    u8 unknown_8948[0x18];
    f32 fade;
    f32 fade_speed;
    u32 color;
    f32 unknown_896C;
    s32 unknown_8970;
    u8 unknown_8974[0x10];
    s16 unknown_8984;
    s16 free_controller;
    s16 unknown_8988;
    s16 unknown_898A;
    u8 unknown_898C[0x2A];
    s8 unknown_89B6;
    u8 unknown_89B7[0x3];
    s8 other_stage;
    u8 unknown_89BB[0x1];
    s8 unknown_89BC;
    u8 unknown_89BD[0x12B];
    u32 flags;
    u8 unknown_8AEC;
    s8 unknown_8AED;
    u8 unknown_8AEE[0x3];
    s8 unknown_8AF1;
    s8 unknown_8AF2;
    s8 unknown_8AF3;
    s8 unknown_8AF4;
    s8 stage;
    s8 unknown_8AF6;
    u8 unknown_8AF7[0x2];
    s8 unknown_8AF9;
    s8 is_large;
    s8 unknown_8AFB;
} Scene;

typedef struct Controller {
    u8 unknown_00[0xC];
    s32 is_used;
    u8 unknown_10[0x4C];
} Controller;

extern Scene *g_render_data_base;
extern Controller *D_00428154;
extern s8 D_00428074;

typedef struct Save {
    u8 unknown_00[0x1A];
    s8 stage, unknown_1B;
} Save;

extern Save D_0046A5B0;
extern s16 D_00496098[], D_0049609A[];
extern f32 *func_0021EC20(void);
extern void set_render_feature_bit_0(s32);
extern void set_render_scalar_value(f32);
extern void initialize_shared_render_vector_state(void);

static inline void set_flags(u32 kept, u32 flags)
{
    Scene *scene = g_render_data_base;

    if (scene == NULL)
        return;
    scene->flags &= kept;
    scene->flags |= flags;
}

static inline void stop_fade(void)
{
    Scene *scene = g_render_data_base;

    scene->fade = 0.0f;
    scene->fade_speed = 0.0f;
}

void func_001B1010(s32 is_restart)
{
    Scene *scene = g_render_data_base;
    Actor *actors = scene->actors;
    f32 *value = func_0021EC20();
    s32 i;

    scene->count = scene->requested_count == 0 ? 2 : scene->requested_count;
    scene->requested_count = scene->count;
    if (scene->count == 2) {
        actors[0].opponent = &actors[1];
        actors[1].opponent = &actors[0];
    }
    scene->stage = scene->requested_stage;
    scene->is_large = 0;
    switch (scene->mode) {
    case 0:
        if (is_restart == 0) {
            if (scene->unknown_07F0 != -1)
                scene->phase = 0;
            else
                scene->phase = 3;
        } else {
            scene->phase = 3;
        }
        scene->stage = D_00496098[0];
        break;
    case 1:
        if (is_restart == 0)
            scene->phase = 1;
        else
            scene->phase = 2;
        scene->stage = D_0049609A[0];
        break;
    case 2:
        scene->phase = 2;
        scene->stage = D_0046A5B0.stage;
        scene->stage = scene->stage <= 1 ? scene->stage : 2;
        scene->unknown_8AF6 = D_0046A5B0.unknown_1B;
        scene->is_large = D_0046A5B0.stage >= 3;
        break;
    case 3:
        scene->phase = 4;
        scene->stage = g_render_data_base->other_stage;
        break;
    case 4:
        scene->phase = 4;
        break;
    case 6:
        scene->phase = 4;
        scene->stage = 4;
        break;
    case 5:
        if (is_restart == 0) {
            if (scene->unknown_07F0 != -1)
                scene->phase = 0;
            else
                scene->phase = 3;
        } else {
            scene->phase = 3;
        }
        scene->stage = D_00496098[0];
        break;
    default:
        scene->phase = 1;
        scene->stage = 4;
        break;
    }
    scene->flags = 0;
    if (scene->match_type == 5)
        set_flags(~0, 0xE);
    scene->speed = scene->base_speed = D_00428074 != 3 ? 1.0f : 1.2f;
    scene->is_paused = 0;
    scene->unknown_8AF4 = 0;
    scene->unknown_8AF1 = 0;
    scene->unknown_893C = -1;
    scene->unknown_8940 = -1;
    scene->unknown_8944 = -1;
    scene->unknown_8984 = 0;
    scene->unknown_8988 = -1;
    scene->unknown_898A = -1;
    scene->unknown_89B6 = 0;
    scene->free_controller = 0;
    for (i = 0; i < 2; i++) {
        if (D_00428154[i].is_used == 0) {
            scene->free_controller = i;
            break;
        }
    }
    scene->unknown_8AED = 0;
    scene->unknown_8AF2 = 0;
    scene->unknown_8AF3 = -1;
    scene->unknown_896C = 0.0f;
    scene->color = 0x200800;
    scene->unknown_896C = 0.0f;
    scene->unknown_8970 = 0;
    scene->unknown_8AF9 = 0;
    scene->unknown_8AFB = -1;
    stop_fade();
    set_render_feature_bit_0(0);
    set_render_scalar_value(scene->speed);
    if (scene->initial_value < 0)
        *value = scene->initial_value;
    scene->unknown_89BC = 0;
    initialize_shared_render_vector_state();
}
