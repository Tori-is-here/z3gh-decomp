#include "dialog_tcb.h"
#include "dialog_tables.h"
/* Frame callback layout follows the accepted register_tcb interface.
 * Pinned retail constructor evidence is in the companion receipt. */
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
    void *source;
    u8 *header;
    u8 *dialog_left, *dialog_right, *transition_left, *transition_right;
    u8 reserved_18, transition_left_active, transition_right_active, reserved_1b;
    RenderRecordNode *node; f32 opacity,remaining;
} RenderState;
extern u8 *D_004282F8;
extern u32 D_00428300,D_004282FC,g_mode_render_context_reset_word_00427EB8;
extern s16 func_00318E30(void *);
extern void func_00318F00(void *);
extern s8 func_00282AF0(void *);
extern void func_002831D0(u8 *);
/* Both callers pass 255; the transition task stores its low byte. */
extern u8 *func_00319140(u8,u8,u8);
extern void set_resource_translation_context(u8 *,s32);
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void collect_render_queue_records(u8 *);
extern void func_00315D40(tcb_record *);
void func_00315BA0(tcb_record *task) {
    RenderState *state=(RenderState *)task->rest[1];
    RenderRecordNode *nodes[1]={0};
    s32 i;
    u8 *header;
    nodes[0]=state->node;
    header=state->header;
    D_004282F8=header; D_00428300=0x2000; D_004282FC=0;
    set_resource_translation_context(header,0x2000);
    g_mode_render_context_reset_word_00427EB8=0;
    for(i=0;i<1;i++) {
        RenderRecordNode *node=nodes[i];
        if(node) { advance_render_animation_node(node,1.0f); collect_render_queue_records((u8 *)node); }
    }
    if (state->transition_right_active) {
        if (func_00318E30(state->transition_right)!=7) return;
        func_00318F00(state->transition_right);
        state->transition_right=0;
        state->dialog_right=func_00283360(5,135,0,-1,DIALOG_SELECTION_BYTE(D_00578816, 1),DIALOG_SELECTION_BYTE(D_0057881A, 1),0,3);
        state->transition_right_active=0;
    } else {
        if (func_00282AF0(state->dialog_right)<8) return;
        func_002831D0(state->dialog_right);
        state->dialog_right=0;
        state->transition_right=func_00319140(5,1,0xff);
        state->transition_right_active=1;
    }
    D_00578812[1]=state->transition_right_active;
    task->frame_callback=func_00315D40==0 ? 0 : func_00315D40;
}
