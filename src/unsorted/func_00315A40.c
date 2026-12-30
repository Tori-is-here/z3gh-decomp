#include "m2c_prelude.h"

/* Mode 2 reuses the right-panel owner and its distinct overlay child. */
typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16]; u32 match_mask,match_value; volatile u32 priority;
    void (*frame_callback)(tcb_record *); void (*retire_callback)(tcb_record *);
    tcb_record *previous,*next; u32 rest[5]; char payload[1];
};
typedef struct AnimationContext { u8 pad[0x10]; void *secondary; } AnimationContext;
typedef struct { AnimationContext *context; u32 flags; s32 mask; u32 modes; f32 frame; } RenderRecordNode;
typedef struct {
    u8 *source, *header;
    tcb_record *dialog[2];
    u8 *transition[2];
    u8 reserved_18, transition_active[2], reserved_1b;
    RenderRecordNode *node;
    f32 opacity, remaining;
} RenderState;
typedef struct { u8 prefix[0x10]; tcb_record *overlay; } FadeScene;
typedef struct { f32 red, green, blue, alpha; } FadeColor;
extern u8 *D_004282F8;
extern u32 D_004282FC,D_00428300,D_00427EB8;
extern void set_resource_translation_context(u8 *,s32);
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void collect_render_queue_records(u8 *);
extern void func_00294360(void),func_002F06D0(u8),dispatch_scene_runtime_mode(void);
extern f32 D_0042803C;
extern void *D_00428570;
extern u8 D_0046A5C9[];
extern s16 D_0057E7F4[];

void func_00315A40(tcb_record *task)
{
    u8 selection;
    FadeScene *scene = D_00428570;
    RenderState *state = (RenderState *)task->rest[1];
    if (state->opacity < 1.0f)
        state->opacity += 0.05f * D_0042803C;
    if (!(state->opacity <= 1.0f))
        state->opacity = 1.0f;
    if (state->opacity < 1.0f) {
        RenderRecordNode *nodes[1] = {0};
        long current;
        u8 *header;
        FadeColor *color;
        s32 i;
        f32 opacity;
        current = (s32)state->node;
        header = state->header;
        D_004282F8 = header;
        D_00428300 = 0x2000;
        D_004282FC = 0;
        set_resource_translation_context(header, 0x2000);
        D_00427EB8 = 0;
        for (i = 0; i < 1; i++) {
            RenderRecordNode *node = (RenderRecordNode *)current;
            if (node) {
                advance_render_animation_node(node, 1.0f);
                collect_render_queue_records((u8 *)node);
            }
        }

        opacity = state->opacity;
        color = (FadeColor *)(((u8 *)scene->overlay) + 0x30);
        ((FadeColor *)(((u8 *)scene->overlay) + 0x30))->red = 0.0f;
        color->green = 0.0f;
        color->blue = 0.0f;
        color->alpha = opacity;
        return;
    }
    func_00294360();
    selection = D_0046A5C9[0];
    D_0057E7F4[0] = -1;
    func_002F06D0(selection);
    dispatch_scene_runtime_mode();
}
