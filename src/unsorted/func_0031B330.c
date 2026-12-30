#include "m2c_prelude.h"
#include "task_callback.h"
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
typedef struct Work { void *first; void *second; u8 unknown_08[6]; s8 choice; s8 state; s32 unknown_10; f32 time; } Work;
extern u8 *g_mode_reset_word_0042858C;
extern f32 D_0042803C;
extern void flush_render_queue_records(void);
extern void func_00134600(void *, s32);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void func_001F3340(void);
extern void func_002ED860(s32, s32);
extern void func_002ED840(s32, s32, s32);
extern void func_0031B2C0(), func_0031B2D0();
void func_0031B330(u8 *task)
{
    Work *work = *(Work **)(task + 0x30);
    u8 *screen = g_mode_reset_word_0042858C;

    flush_render_queue_records();
    func_00134600(0, 0);
    use_textures(*(u8 **)(screen + 0xC), 0x6000);
    if (work->first) {
        advance_render_animation_node(work->first, 1.0f);
        collect_render_queue_records(work->first);
    }
    if (work->second) {
        advance_render_animation_node(work->second, 1.0f);
        collect_render_queue_records(work->second);
    }
    work->time -= D_0042803C;
    if (work->time <= 0.0f) {
        if (work->choice == 1) {
            func_001F3340();
            func_002ED860(0x4000, 0);
            func_002ED840(6, -1, 0);
            set_task_callback(task, func_0031B2D0);
        } else {
            work->state = 4;
            set_task_callback(task, func_0031B2C0);
        }
    }
}
