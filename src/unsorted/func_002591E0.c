#include "m2c_prelude.h"
typedef struct Archive { u8 unknown_00[0x1C]; void **timelines; } Archive;
typedef struct Scene { u8 unknown_0000[0x10EC]; void *resources; s32 unknown_10F0; Archive *archive; } Scene;
typedef struct Match { u8 unknown_00[8]; f32 frame; u8 unknown_0C[0x14]; s16 left_character; s16 right_character; } Match;
typedef struct Work { Match *match; void *background; u8 unknown_08[0x18]; void *panels[2][2]; void *overlay; } Work;
typedef struct Task { u8 unknown_00[0x30]; Work work; } Task;
typedef struct Contest { s32 unknown_00; s32 mode; u8 unknown_08[0x14]; u16 left; u16 right; } Contest;
typedef struct ContestTask { u8 unknown_00[0x30]; Contest contest; } ContestTask;
extern Scene *D_00427A04;
extern ContestTask *D_00543284[];
extern void *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_00427EB8;
extern s32 func_0021E7B0(s32);
extern void set_resource_translation_context(void *, s32);
extern void set_render_dispatch_mode(s32);
extern void collect_and_render_records_for_node(void *);
extern void flush_pending_render_dma_chain(void);
extern s32 find_character_animation_scale_key_index(s32);
extern void prepare_and_render_timeline_record(void *, f32);
static inline void select_resources(void *data, s32 base)
{
    D_004282F8 = data;
    D_00428300 = base;
    D_004282FC = 0;
    set_resource_translation_context(data, base);
    D_00427EB8 = 0;
}
static inline s32 get_contest_result(void)
{
    ContestTask *task = D_00543284[0];
    Contest *contest;

    if (task == 0)
        return -2;
    contest = &task->contest;
    if (contest->mode == 1)
        return -1;
    if (contest->right == 0)
        return 1;
    if (contest->left == contest->right || contest->left == 0)
        return 0;
    return 1;
}
void func_002591E0(Task *task)
{
    Work *work = &task->work;
    void *match = work->match;
    Scene *scene = D_00427A04;
    s32 row;
    s32 column;
    s32 timeline;

    if (func_0021E7B0(0x80000000) == 0)
        return;
    select_resources(scene->resources, 0x04000000);
    set_render_dispatch_mode(1);
    collect_and_render_records_for_node(work->background);
    flush_pending_render_dma_chain();
    for (row = 0; row < 2; row++) {
        for (column = 0; column < 2; column++) {
            if (work->panels[row][column] != 0)
                collect_and_render_records_for_node(work->panels[row][column]);
        }
    }
    set_render_dispatch_mode(0);
    if (get_contest_result() == 1)
        timeline = find_character_animation_scale_key_index(((Match *)match)->left_character) & 1 ? 0xB2 : 0xB1;
    else
        timeline = find_character_animation_scale_key_index(((Match *)match)->right_character) & 1 ? 0xB4 : 0xB3;
    prepare_and_render_timeline_record(scene->archive->timelines[timeline], ((Match *)match)->frame);
    collect_and_render_records_for_node(work->overlay);
}
