#include "m2c_prelude.h"
/* Mode 2 initial timer uses the same owner state as the right dialog panels. */
typedef struct tcb_record tcb_record;
struct tcb_record {
    char name[16]; u32 match_mask,match_value;
    volatile u32 priority;
    void (*frame_callback)(tcb_record *);
    void (*retire_callback)(tcb_record *);
    tcb_record *previous,*next; u32 rest[5]; char payload[1];
};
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
    u8 *source, *header;
    tcb_record *dialog[2];
    u8 *transition[2];
    u8 reserved_18, transition_active[2], reserved_1b;
    RenderRecordNode *node;
    f32 opacity, remaining;
} RenderState;
extern u8 *D_004282F8;
extern u32 D_00428300,D_004282FC,g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void set_resource_translation_context(u8 *,s32);
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void collect_render_queue_records(u8 *);
extern void func_00316270(tcb_record *);
void func_003165E0(tcb_record *task) {
    RenderState *state=(RenderState *)task->rest[1];
    RenderRecordNode *nodes[1]={0};
    s32 i;
    u8 *header;
    f32 remaining;
    nodes[0]=state->node;
    header=state->header;
    D_004282F8=header; D_00428300=0x2000; D_004282FC=0;
    set_resource_translation_context(header,0x2000);
    g_mode_render_context_reset_word_00427EB8=0;
    for(i=0;i<1;i++) {
        RenderRecordNode *node=nodes[i];
        if(node) { advance_render_animation_node(node,1.0f); collect_render_queue_records((u8 *)node); }
    }
    remaining=state->remaining-D_0042803C;
    state->remaining=remaining;
    if (remaining <= 0.0f) {
        state->remaining = 180.0f;
        /* Retail normalizes the resolved successor address to null before storing. */
        task->frame_callback = func_00316270 == 0 ? 0 : func_00316270;
    }
}
