#include "m2c_prelude.h"
#include "tcb_scheduler.h"
#include <stddef.h>

/* Same prefix/field types as the selected 0022C060 implementation. */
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
    u8 reserved00[4];
    u8 *renderHeader;
    RenderRecordNode *node;
    u8 reserved0C[0xC4 - 0x0C];
    u8 phase;
    u8 reservedC5[0xD8 - 0xC5];
    f32 timeRemaining;
    u8 reservedDC[0xE4 - 0xDC];
} SceneTransition;

extern s32 D_00427EB8;
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(RenderRecordNode *, f32);
extern void collect_render_queue_records(u8 *);
extern void flush_render_queue_records(void);
extern void func_00134600(const f32 *fourCoordinates, s32 mode);
extern void func_002C89D0(SceneTransition *);
extern void func_002CA320(tcb_record *);

typedef void (*TaskCallback)(tcb_record *);

void func_002CA860(tcb_record *record)
{
    TaskCallback callback;
    SceneTransition *state = (SceneTransition *)(*((u32 *)(((u8 *)record) + 0x30)));
    RenderRecordNode *node;
    u8 *header;
    f32 remaining;
    header = state->renderHeader;
    D_004282F8 = header;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(header, 0x2000);
    D_00427EB8 = 0;
    header = state->renderHeader;
    D_004282F8 = header;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(header, 0x2000);
    D_00427EB8 = 0;
    node = state->node;
    if (node != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records((u8 *)node);
    }
    func_002C89D0(state);
    flush_render_queue_records();
    func_00134600(0, 0);
    remaining = state->timeRemaining - D_0042803C;
    state->timeRemaining = remaining;
    if (remaining <= 0.0f) {
        state->phase = 0xB;
        if (&func_002CA320 == 0)
            callback = 0;
        else
            callback = &func_002CA320;
        *((s32 *)(((u8 *)record) + 0x1C)) = (s32)callback;
    }
}
