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
typedef struct Source { u8 unknown_00[0x14]; void **nodes; } Source;
typedef struct Screen { u8 unknown_00[8]; Source *source; u8 *textures; } Screen;
typedef struct Work { s8 state; s8 loaded; u8 unknown_02[5]; u8 second_player; u8 unknown_08[0x48]; void *node; } Work;
extern Screen *g_mode_reset_word_004283B0;
extern void func_0027F4B0(Work *);
extern s32 func_00300250(void);
extern void func_003003A0(void);
extern void func_00281910();
extern void collect_render_node_graph();
extern void *build_render_node_from_source(void *, f32);
void func_00281810(u8 *task)
{
    Work *work = *(Work **)(task + 0x30);

    func_0027F4B0(work);
    if ((s16)func_00300250() != 4)
        return;
    {
        Screen *screen;
        s32 side;

        func_003003A0();
        work->state = 4;
        side = !work->second_player;
        screen = g_mode_reset_word_004283B0;
        if (work->loaded != 1) {
            work->loaded = 1;
            use_textures(screen->textures, 0x3000);
            if (work->node)
                collect_render_node_graph(work->node, 1);
            work->node = build_render_node_from_source(screen->source->nodes[side], 0.0f);
        }
        set_task_callback(task, func_00281910);
    }
}
