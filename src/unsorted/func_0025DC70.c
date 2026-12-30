#include "m2c_prelude.h"
#include <stddef.h>

#include "preview_panel_task.h"

typedef struct { u8 pad00[0x14]; void **sources; } PreviewBank;
typedef struct {
    u8 pad000[0x10EC];
    u8 *header;
    u8 pad10F0[4];
    PreviewBank *bank;
} PreviewAssets;
typedef struct { u8 pad0000[0x892C]; s32 paused; } PreviewGame;
typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { unsigned __int128 b, c; } Pair;
typedef struct { Vec4 a; Pair pair; Vec4 d, e; } RenderStateRecord;

extern PreviewGame *D_00428160;
extern PreviewAssets *D_00427A04;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8;
extern f32 D_00428304;

extern void set_resource_translation_context(u8 *, s32);
typedef struct RenderRecordNode RenderRecordNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct Node Node;
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void set_render_record_value(Node *, s32, f32);
extern void update_render_animation_node(RenderRecordNode *);
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern PreviewNode *build_render_node_from_source(void *, f32);
extern void push_render_state_record(const RenderStateRecord *);
extern void pop_render_state_record(void);
extern s32 func_0021EA90(s32);
extern void func_001EA470(s32, s32, u32, void *, f32, f32);
extern void func_0025DA20(PreviewTask *);

void func_0025DC70(PreviewTask *task)
{
    PreviewAssets *assets = D_00427A04;
    PreviewState *state = &task->data.preview;
    PreviewDrawingState *drawing = &state->drawing_task->data.drawing;
    s32 i;
    s32 action;
    func_0021EA90(state->character);
    if ((D_00428160 != 0) ? (D_00428160->paused) : (0))
        return;
    state->frame += D_00428304;
    {
        u8 *header = assets->header;
        D_004282F8 = header;
        D_00428300 = 0x04000000;
        D_004282FC = 0;
        set_resource_translation_context(header, 0x04000000);
    }
    D_00427EB8 = 0;
    action = state->action;
    if (action != 0 && state->selected < 5) {
        PreviewNode *item = drawing->items[state->selected];
        if (action == 1) {
            if (item && item->child)
                collect_render_node_graph((CollectRenderNode *)item->child, 1);
            item->child = 0;
            push_render_state_record(0);
            item->child = build_render_node_from_source(assets->bank->sources[15], 0.0f);
            pop_render_state_record();
            ++state->selected;
            if (state->selected == 5)
                func_001EA470(1, 0x29, 0, 0, 0.0f, 1.0f);
            else
                func_001EA470(1, 0x28, 0, 0, 0.0f, 1.0f);
        } else {
            state->reset_requested = 1;
            if (drawing->detail)
                collect_render_node_graph((CollectRenderNode *)drawing->detail, 1);
            drawing->detail = 0;
            drawing->detail = build_render_node_from_source(assets->bank->sources[9], state->selected);
            func_001EA470(1, 0x2A, 0, 0, 0.0f, 1.0f);
        }
    }
    state->action = 0;
    push_render_state_record(0);
    i = 0;
    do {
        f32 u_min;
        f32 u_max;
        advance_render_animation_node((RenderRecordNode *)drawing->items[i], 1.0f);
        u_min = 128.5f;
        u_max = 159.5f;
        switch (state->style[i] & 0xF) {
        case 1:
            u_min = 0.5f;
            u_max = 31.5f;
            break;

        case 2:
            u_min = 32.5f;
            u_max = 63.5f;
            break;

        case 8:
            u_min = 64.5f;
            u_max = 95.5f;
            break;

        case 4:
            u_min = 96.5f;
            u_max = 127.5f;
            break;
        }

        if (drawing->items[i]) {
            drawing->items[i]->child->sprite->u_min = u_min;
            drawing->items[i]->child->sprite->u_max = u_max;
        }
        ++i;
    } while (i < 5);
    set_render_record_value((Node *)drawing->detail, 0, state->selected);
    set_render_record_value((Node *)drawing->detail->child, 1, state->frame);
    update_render_animation_node((RenderRecordNode *)drawing->detail);
    advance_render_animation_node((RenderRecordNode *)drawing->banner, 1.0f);
    advance_render_animation_node((RenderRecordNode *)drawing->caption, 1.0f);
    advance_render_animation_node((RenderRecordNode *)drawing->screen, 1.0f);
    pop_render_state_record();
    if (!(state->frame < state->action_timeout) || state->selected == 5) {
        if (state->selected == 5) {
            state->phase = 2;
            state->frame = 0.0f;
            task->callback = (func_0025DA20 == 0) ? (0) : (func_0025DA20);
        } else {
            state->reset_requested = 1;
            set_render_record_value((Node *)drawing->caption, 1, 180.0f);
            update_render_animation_node((RenderRecordNode *)drawing->caption);
        }
        if (drawing->detail)
            collect_render_node_graph((CollectRenderNode *)drawing->detail, 1);
        drawing->detail = 0;
    }
    if (state->reset_requested == 1) {
        state->phase = 2;
        state->frame = 0.0f;
        push_render_state_record(0);
        if (drawing->screen)
            collect_render_node_graph((CollectRenderNode *)drawing->screen, 1);
        drawing->screen = 0;
        drawing->screen = build_render_node_from_source(assets->bank->sources[4], 0.0f);
        i = 0;
        do {
            PreviewNode *item = drawing->items[i];
            if (item && item->child)
                collect_render_node_graph((CollectRenderNode *)item->child, 1);
            item->child = 0;
            item->child = build_render_node_from_source(assets->bank->sources[16], 0.0f);
            ++i;
        } while (i < 5);
        pop_render_state_record();
        {
            void (*callback)(PreviewTask *) = func_0025DA20;
            if (((s32)func_0025DA20) == 0)
                callback = 0;
            task->callback = callback;
            return;
        }
    }
}
