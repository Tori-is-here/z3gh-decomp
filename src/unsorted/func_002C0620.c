#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Announcer { u8 unknown_00[0x54]; void *display; u8 unknown_58[0x1A]; u8 line; u8 unknown_73[2]; u8 step; u8 unknown_76[6]; f32 timer; } Announcer;
typedef struct Task { u8 unknown_00[0x1C]; void *callback; u8 unknown_20[0x10]; Announcer *announcer; } Task;
typedef struct Mode { u8 unknown_00[0x10]; u8 *textures; } Mode;
extern Mode *g_mode_reset_word_004284D8;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void set_resource_translation_context(u8 *, s32);
extern void func_002BF010(Announcer *);
extern void func_002C84A0(void *, s16);
extern void func_002BEB40(Announcer *);
extern void flush_render_queue_records(void);
extern void func_002C0250();
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
void func_002C0620(Task *task)
{
    Announcer *announcer = task->announcer;
    use_textures(g_mode_reset_word_004284D8->textures, 0x1000);
    func_002BF010(announcer);
    flush_render_queue_records();
    if ((announcer->timer -= D_0042803C) <= 0.0f) {
        announcer->step = 9;
        func_002C84A0(announcer->display, announcer->line + 3);
        func_002BEB40(announcer);
        set_task_callback(task, func_002C0250);
    }
}
