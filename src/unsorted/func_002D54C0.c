#include "m2c_prelude.h"

typedef struct Effect {
    void *owner;
} Effect;
typedef struct EffectTask {
    u8 unknown_00[0x30];
    Effect effect;
} EffectTask;
typedef struct Work {
    EffectTask *task;
    f32 duration;
    f32 time;
    s32 player;
} Work;
typedef struct Task {
    u8 unknown_00[0x30];
    Work work;
} Task;
typedef struct Panel {
    u8 unknown_0000[0x10B0];
    s32 flags;
} Panel;
extern u8 *g_render_data_base;
extern f32 D_00428304;
extern s32 D_004284EC;
extern Panel *D_00427A04;
extern s32 *func_0021EC40(s32);
extern u8 *func_0021EC70(s32);
extern void func_002D4BC0(Effect *, u8 *, s32);
extern void func_002D4EE0(Effect *, u8 *, s32, s32);
extern s32 find_character_animation_scale_key_index(s32);
extern void retire_tcb_record(void *);

static inline s32 is_paused(void)
{
    return g_render_data_base ? *(s32 *)(g_render_data_base + 0x892C) : 0;
}

void func_002D54C0(Task *task)
{
    Panel *panel = D_00427A04;
    Work *work;
    Effect *effect;
    u8 *character;
    s32 scale;

    if (is_paused())
        return;
    work = &task->work;
    effect = &work->task->effect;
    character = func_0021EC70(work->player);
    scale = find_character_animation_scale_key_index(work->player);
    work->time += D_00428304;
    if ((*func_0021EC40(work->player) & 0x80) && !(panel->flags & 8)) {
        if (D_004284EC == 0) {
            func_002D4EE0(effect, character, scale, 1);
            D_004284EC = 1;
        }
    } else {
        D_004284EC = 0;
    }
    func_002D4BC0(effect, character, 1);
    if (!(work->time < 30.0f))
        retire_tcb_record(task);
}
