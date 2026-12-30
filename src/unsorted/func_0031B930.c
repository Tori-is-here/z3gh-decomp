#include "m2c_prelude.h"

typedef struct RenderRecordNode RenderRecordNode;

typedef struct {
    RenderRecordNode *nodes[2];
    u8 reserved08[10];
    f32 elapsed;
} TransitionRenderState;

typedef struct {
    u8 reserved00[0xC];
    u8 *header;
} TransitionResources;

extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *g_mode_reset_word_0042858C;

extern void flush_render_queue_records(void);
extern void func_00134600(s32, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void func_0031B1E0(u8 *);
extern void func_0031B7F0(u8 *);

typedef void (*RenderCallback)(u8 *);

void func_0031B930(u8 *task)
{
    TransitionRenderState *state = *(TransitionRenderState **)(task + 0x30);
    TransitionResources *resources = (TransitionResources *)g_mode_reset_word_0042858C;
    RenderCallback callback;
    u8 *header;
    f32 elapsed;

    flush_render_queue_records();
    func_00134600(0, 0);
    header = resources->header;
    D_004282F8 = (s32)header;
    D_00428300 = 0x6000;
    D_004282FC = 0;
    set_resource_translation_context(header, 0x6000);
    g_mode_render_context_reset_word_00427EB8 = 0;
    if (state->nodes[0]) {
        advance_render_animation_node(state->nodes[0], 1.0f);
        collect_render_queue_records((u8 *)state->nodes[0]);
    }
    if (state->nodes[1]) {
        advance_render_animation_node(state->nodes[1], 1.0f);
        collect_render_queue_records((u8 *)state->nodes[1]);
    }
    elapsed = state->elapsed - D_0042803C;
    state->elapsed = elapsed;
    if (elapsed <= 0.0f) {
        func_0031B1E0((u8 *)state);
        callback = func_0031B7F0;
        *(RenderCallback *)(task + 0x1C) = callback == 0 ? 0 : callback;
    }
}
