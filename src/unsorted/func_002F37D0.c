#include "m2c_prelude.h"

typedef struct Work {
    u8 unknown_0000[0x10F0];
    u8 *data;
    u8 unknown_10F4[4];
    u8 *resource;
} Work;

extern u8 *g_render_data_base;
extern Work *D_00427A04;
extern s32 D_0057E804[], D_0057E808[], D_0057E80C[];
extern u8 *D_0057E858[], *D_0057E85C[];
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void prepare_and_render_timeline_record(f32, void *);
extern void collect_and_render_records_for_node(u8 *);
extern void func_002F3630(void);

static inline void select_resources(u8 *data, s32 base)
{
    D_004282F8 = data;
    D_00428300 = base;
    D_004282FC = 0;
    set_resource_translation_context(data, base);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

void func_002F37D0(void)
{
    Work *work = D_00427A04;

    if (*(s8 *)(g_render_data_base + 0x89B5) == 1)
        return;
    if (D_0057E804[0] == 0)
        return;
    if (D_0057E808[0] != 0 || D_0057E80C[0] != 0) {
        select_resources(work->data, 0x4001000);
        prepare_and_render_timeline_record(0.0f, **(void ***)(work->resource + 0x1C));
    }
    if (D_0057E808[0] != 0)
        func_002F3630();
    if (D_0057E80C[0] != 0 && D_0057E858[0] != 0)
        collect_and_render_records_for_node(D_0057E858[0]);
    if (D_0057E85C[0] != 0)
        collect_and_render_records_for_node(D_0057E85C[0]);
}
