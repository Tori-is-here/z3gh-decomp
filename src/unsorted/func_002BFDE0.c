#include "m2c_prelude.h"
#include <stddef.h>

/* Same node prefix and prototype as the accepted definition at 0022C060. */
typedef struct AnimationContext {
    u8 pad[0x10];
    void *secondary;
} AnimationContext;
typedef struct {
    AnimationContext *context;
    u32 flags;
    s32 mask;
    u32 modes;
    f32 frame;
} RenderRecordNode;

typedef struct {
    RenderRecordNode *front[4];
    u8 other10[0x30];
    RenderRecordNode *back[2];
    u8 other48[0x2A];
    u8 selected;
    u8 other73[9];
    f32 timer;
} MenuStep;
typedef void (*TaskStep)(u8 *);

void set_resource_translation_context(u8 *, s32);
void advance_render_animation_node(RenderRecordNode *, f32);
void collect_render_queue_records(u8 *);
void flush_render_queue_records(void);
void func_00289280(s32, s32, s32, s32);
void func_00289150(s32);
void func_002BFBD0(u8 *);
extern u8 *g_mode_reset_word_004284D8;
extern s32 D_004282F8, D_00428300, D_004282FC, D_00427EB8;
extern f32 D_0042803C;
extern s16 D_0040E570[];
extern u8 D_00495599[];

void func_002BFDE0(u8 *task)
{
    MenuStep *state = *((MenuStep **)(task + 0x30));
    u8 *resource = *((u8 **)(g_mode_reset_word_004284D8 + 0x10));
    u8 *manager;
    f32 remaining;
    s32 item;
    TaskStep callback;
    D_004282F8 = (s32)resource;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x1000);
    manager = g_mode_reset_word_004284D8;
    D_00427EB8 = 0;
    {
        RenderRecordNode *nodes[6] = {0};
        RenderRecordNode *node;
        s32 i;
        nodes[0] = state->front[0];
        nodes[1] = state->front[1];
        nodes[2] = state->front[2];
        nodes[3] = state->front[3];
        nodes[4] = state->back[0];
        nodes[5] = state->back[1];
        resource = *((u8 **)(manager + 0x10));
        D_004282F8 = (s32)resource;
        D_00428300 = 0x1000;
        D_004282FC = 0;
        set_resource_translation_context(resource, 0x1000);
        D_00427EB8 = 0;
        for (i = 0; i < 6; ++i) {
            node = nodes[i];
            if (node) {
                advance_render_animation_node(node, 1.0f);
                collect_render_queue_records((u8 *)node);
            }
        }
    }
    flush_render_queue_records();
    remaining = state->timer - D_0042803C;
    state->timer = remaining;
    if (remaining <= 0.0f) {
        item = D_0040E570[state->selected];
        func_00289280(0x2000, item, 1, 0x11403000);
        {
            s32 mode = (D_00495599[item] > 0) ? (0) : (1);
            func_00289150(mode);
        }
        if (func_002BFBD0 == 0) {
            callback = 0;
        } else {
            callback = func_002BFBD0;
        }
        *((TaskStep *)(task + 0x1c)) = callback;
    }
}
