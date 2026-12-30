#include "common.h"
#include "vu_inline.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct RenderStateRecord RenderStateRecord;
typedef union { u128 quad; f32 lane[4]; } Vector;
typedef struct {
    s32 selector0, selector4;
    u8 unknown08[0x10];
    s32 mode;
    RenderRecordNode *node;
} Selection;
typedef struct {
    Vector position;
    RenderRecordNode *node;
    u32 unknown14;
    u8 *resource;
    s32 offset;
    s32 translation;
} NodeData;
typedef struct {
    u8 unknown00[0x20];
    s32 index, stride, count;
    u8 unknown2c[0x14];
    u32 input_mask;
} SelectionState;
extern SelectionState *D_0042847C;
typedef struct { u8 padding[0x23]; s8 flags; } Input;
extern Input D_0046A5B3[];
extern s32 D_00427EB8,D_004282FC,D_00428300;
extern u8 *D_004282F8;
extern void advance_render_animation_node(RenderRecordNode *,f32);
extern void apply_render_position_vector(const f32 *);
extern void collect_render_queue_records(u8 *);
extern void pop_render_state_record(void);
extern void push_render_state_record(const RenderStateRecord *);
extern void set_resource_translation_context(u8 *,s32);
void func_002A5830(Selection *arg0, NodeData *arg1)
{
    Vector position;
    s32 mode;
    u8 *resource1;
    u8 *resource2;
    u32 mask;
    s32 stride;
    s32 offset1;
    s32 offset2;
    s32 index;
    s32 count;
    s32 input;
    s32 translation1;
    s32 translation2;
    SelectionState *state;
    mode = arg0->mode;
    state = D_0042847C;
    switch (mode) {
    case 0:
        break;

    case 1:

    case 2:

    default: {
        const Input *menu;
        SelectionState *current = D_0042847C;
        menu = D_0046A5B3;
        index = current->index;
        stride = current->stride;
        count = current->count;
        input = menu->flags;
        vu_copy((u8 *)(&position), arg1);
    }
        position.lane[1] += (f32)(stride * index);
        if (arg0->selector4 >= 0) {
            push_render_state_record(0);
            apply_render_position_vector(position.lane);
            translation1 = arg1->translation;
            offset1 = arg1->offset;
            resource1 = arg1->resource;
            D_004282F8 = resource1;
            D_00428300 = offset1;
            D_004282FC = translation1;
            set_resource_translation_context(resource1, offset1);
            D_00427EB8 = translation1;
            advance_render_animation_node(arg1->node, 1.0f);
            pop_render_state_record();
            collect_render_queue_records((u8 *)arg1->node);
        }
        if (arg0->selector0 >= 0) {
            push_render_state_record(0);
            apply_render_position_vector(position.lane);
            translation2 = arg1->translation;
            offset2 = arg1->offset;
            resource2 = arg1->resource;
            D_004282F8 = resource2;
            D_00428300 = offset2;
            D_004282FC = translation2;
            set_resource_translation_context(resource2, offset2);
            D_00427EB8 = translation2;
            advance_render_animation_node(arg0->node, 1.0f);
            pop_render_state_record();
            collect_render_queue_records((u8 *)arg0->node);
            mask = state->input_mask;
            if (input & 0x10 & mask) {
                index -= 1;
                if (index < 0)
                    index = count - 1;
            } else if (input & 0x40 & mask) {
                index += 1;
                if (index >= count)
                    index = 0;
            }
            D_0042847C->index = index;
        }
        break;
    }
}
