#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Effect {
    void *owner;
    u8 unknown_04[0x10];
    void *node;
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
    u8 unknown_10B4[0x5C];
    u8 *textures;
} Panel;
extern u8 *g_render_data_base;
extern f32 D_00428304;
extern s32 D_004284EC;
extern Panel *D_00427A04;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s32 *func_0021EC40(s32);
extern u8 *func_0021EC70(s32);
extern void func_002D4BC0(Effect *, u8 *, s32);
extern void func_002D4EE0(Effect *, u8 *, s32, s32);
extern void func_002D5600(Task *);
extern s32 find_character_animation_scale_key_index(s32);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(void *, f32);

static inline s32 character_flags(Work *work)
{
    return *func_0021EC40(work->player);
}

static inline s32 is_paused(void)
{
    return g_render_data_base ? *(s32 *)(g_render_data_base + 0x892C) : 0;
}

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_002D57C0(Task *task)
{
    Panel *panel = D_00427A04;
    Work *work;
    Effect *effect;
    u8 *character;
    u32 scale;

    scale = is_paused();
    if (scale)
        return;
    work = &task->work;
    effect = &work->task->effect;
    character = func_0021EC70(work->player);
    scale = find_character_animation_scale_key_index(work->player);
    work->time += D_00428304;
    if ((character_flags(work) & 0x80) && !(panel->flags & 8)) {
        if (D_004284EC == 0) {
            func_002D4EE0(effect, character, scale, 0);
            D_004284EC = 1;
        }
    } else {
        D_004284EC = 0;
    }
    func_002D4BC0(effect, character, 0);
    use_textures(panel->textures, 0x4010000);
    advance_render_animation_node(effect->node, 1.0f);
    if (!(work->time < 30.0f)) {
        func_002D4EE0(effect, character, scale, 2);
        set_task_callback(task, func_002D5600);
    }
}
