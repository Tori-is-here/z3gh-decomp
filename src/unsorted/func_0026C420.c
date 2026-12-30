#include "m2c_prelude.h"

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
typedef struct Work { void *first; void *second[2]; u8 unknown_0C[0x20]; void *third[2]; u8 unknown_34[0x28]; f32 time; u8 unknown_60[7]; s8 mode; } Work;
extern u8 *g_mode_reset_word_00428388;
extern f32 D_0042803C;
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void flush_render_queue_records(void);
extern void func_0026B670(Work *);
extern void func_0026B310(Work *);
extern void func_00285780(s32, s32);
extern void func_0026CFA0(void);
static inline void draw_node(void *node)
{
    if (node) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
}
void func_0026C420(u8 *task)
{
    Work *work = *(Work **)(task + 0x30);
    s32 i;
    s32 j;

    use_textures(*(u8 **)(g_mode_reset_word_00428388 + 0x10), 0x1000);
    draw_node(work->first);
    for (i = 0; i < 2; i++)
        draw_node(work->third[i]);
    func_0026B670(work);
    func_0026B310(work);
    for (j = 0; j < 2; j++)
        draw_node(work->second[j]);
    flush_render_queue_records();
    work->time -= D_0042803C;
    if (!(work->time <= 0.0f))
        return;
    func_00285780(0, work->mode);
    func_0026CFA0();
}
