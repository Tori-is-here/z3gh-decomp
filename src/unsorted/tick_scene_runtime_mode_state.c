#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Resources {
    u8 unknown_00[0x1C];
    s32 *animations;
} Resources;

typedef struct Work {
    u8 unknown_00[0xC];
    Resources *resources;
    u8 unknown_10[0xC];
    s32 state;
    s32 time;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work work;
} Task;

extern Task *g_scene_runtime_mode_task_004284FC;
extern f32 D_0042803C;
extern f32 D_004960D0[];
extern u16 D_0058664E[], D_00586706[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern s32 query_render_animation_mask(s32, f32);
extern void transition_scene_runtime_mode_back_to_tick(void);
extern void update_scene_runtime_mode_rendering(void);

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void advance_time(void)
{
    Work *work = &g_scene_runtime_mode_task_004284FC->work;
    if (work->state >= 3)
        work->time++;
}

/* Advances a scene and changes its state when an animation ends or a button is pressed. */
void tick_scene_runtime_mode_state(Task *task)
{
    Work *work;
    s32 mask;
    advance_time();
    update_scene_runtime_mode_rendering();
    work = &task->work;
    if (work->state != 4) {
        mask = query_render_animation_mask(work->resources->animations[work->state >= 5 ? 1 : 0],
                                           work->time * D_0042803C);
        switch (work->state) {
        case 3:
            if (mask == 0xFF)
                work->state = 4;
            break;
        case 5:
            if (mask == 0xFF) {
                work->state = 6;
                set_task_callback(task, transition_scene_runtime_mode_back_to_tick);
            }
            break;
        }
    } else if ((D_0058664E[0] | D_00586706[0]) & 0x5000) {
        play_sound(0x16);
        work->time = 0;
        work->state = 5;
    }
}
