#include "m2c_prelude.h"

typedef struct Set { s32 values[3]; } Set;
typedef struct Work { s32 unknown_00; s32 kind; s32 unknown_08; u8 unknown_0C[0xC]; u8 *entry; } Work;
typedef struct Task { u8 unknown_00[0x30]; Work work; } Task;
typedef struct Keys { u8 unknown_00[0x14]; s32 *keys; } Keys;
typedef struct Panel { u8 unknown_0000[0x1110]; u8 *textures; Keys *keys; } Panel;
extern Task *D_00543260[];
extern Panel *D_00427A04;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void mark_render_active_entry(u8 *, s32);
extern u8 *enqueue_render_graph_source_by_key(s32, s32, s32, u32);
static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}
s32 func_0025E810(s32 player, s32 kind)
{
    Panel *panel = D_00427A04;
    s32 bases[3] = {0, 2, 4};
    Task *task = D_00543260[player];
    Work *work;
    if (task == 0)
        return 0;
    work = &task->work;
    if (work->kind == kind)
        return 1;
    mark_render_active_entry(work->entry, 1);
    use_textures(panel->textures, 0x4010000);
    work->entry = enqueue_render_graph_source_by_key(panel->keys->keys[(player & 1) + bases[kind]], 0x1000, 0x2000008, 0x3A30);
    work->kind = kind;
    work->unknown_08 = 0;
    return 1;
}
