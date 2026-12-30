#include "m2c_prelude.h"

#include "preview_panel_task.h"
typedef struct {u8 unknown00[0x14]; void **sources;} ModelBank;
typedef struct {u8 unknown00[0x10ec]; u8 *translation; u32 unknown_10f0; ModelBank *bank;} SceneAssets;
typedef struct {u8 unknown00[0x892c]; s32 paused;} BattleRuntime;

extern SceneAssets *D_00427A04;
extern BattleRuntime *g_render_data_base;
extern f32 D_00428304;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s32 func_0021EA90(s32);
extern void set_resource_translation_context(u8 *,s32);
typedef struct RenderStateRecord RenderStateRecord;
extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
typedef struct RenderRecordNode RenderRecordNode;
extern void advance_render_animation_node(RenderRecordNode *, f32);
typedef struct CollectRenderNode CollectRenderNode;
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern PreviewNode *build_render_node_from_source(const void *, f32);
extern void func_0025D920(void *);

void func_0025DA20(PreviewTask *task)
{
    SceneAssets *assets = D_00427A04;
    PreviewState *state = &task->data.preview;
    PreviewDrawingState *drawing = &state->drawing_task->data.drawing;
    s32 i;
    u8 *translation;
    func_0021EA90(state->character);
    if ((g_render_data_base ? g_render_data_base->paused : 0) != 0) return;
    state->frame += D_00428304;
    translation = assets->translation;
    D_004282F8 = translation;
    D_00428300 = 0x04000000;
    D_004282FC = 0;
    set_resource_translation_context(translation, 0x04000000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    push_render_state_record(0);

    i = 0;
    do {
        f32 u_min, u_max;
        advance_render_animation_node((RenderRecordNode *)drawing->items[i], 1.0f);
        u_min = 128.5f;
        u_max = 159.5f;
        switch (state->style[i] & 0xF) {
        case 1: u_min = 0.5f; u_max = 31.5f; break;
        case 2: u_min = 32.5f; u_max = 63.5f; break;
        case 8: u_min = 64.5f; u_max = 95.5f; break;
        case 4: u_min = 96.5f; u_max = 127.5f; break;
        }
        if (drawing->items[i]) {
            drawing->items[i]->child->sprite->u_min = u_min;
            drawing->items[i]->child->sprite->u_max = u_max;
        }
        ++i;
    } while (i < 5);
    if (drawing->screen) {
        advance_render_animation_node((RenderRecordNode *)drawing->screen, 1.0f);
    }
    pop_render_state_record();
    if (!(state->frame < 60.0f)) {
        state->phase = 3;
        state->frame = 0.0f;
        task->callback = func_0025D920 == 0 ? 0 : (void (*)(PreviewTask *))func_0025D920;
        if (drawing->screen) {
            collect_render_node_graph((CollectRenderNode *)drawing->screen, 1);
        }
        drawing->screen = 0;
        drawing->screen = build_render_node_from_source(assets->bank->sources[5], 0.0f);
    }
}
