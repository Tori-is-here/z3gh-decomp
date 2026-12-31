#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Position { f32 x; f32 y; f32 z; f32 w; } Position;
typedef struct Slide { f32 value; f32 goal; f32 step; } Slide;
typedef struct RenderState {
    f32 position[4];
    f32 scale[4];
    u8 unknown_20[0x30];
} RenderState;
typedef struct RenderNode RenderNode;
typedef struct Item {
    s16 active;
    u8 unknown_02[2];
    RenderNode *frame;
    RenderNode *icon;
    u8 unknown_0C;
    s8 visible;
    u8 unknown_0E[6];
    f32 x;
    f32 y;
} Item;
typedef struct Panel {
    u8 unknown_00[4];
    u8 *resource;
    u8 unknown_08;
    s8 side;
    u8 unknown_0A[2];
    s8 item_count;
    u8 unknown_0D;
    u16 resource_id;
    u8 unknown_10[8];
    f32 x;
    f32 y;
    u8 unknown_20[0xC];
    Item items[1];
} Panel;
extern Slide D_0057E920[];
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_00427EB8;
extern void load_default_render_state_record(RenderState *);
extern void push_render_state_record(const RenderState *);
extern void pop_render_state_record(void);
extern void set_resource_translation_context(u8 *, s32);
extern void apply_render_position_vector(Position *);
extern void advance_render_animation_node(RenderNode *, f32);
extern void collect_render_queue_records(RenderNode *);
static inline void select_resource(u8 *resource, s32 id)
{
    D_004282F8 = resource;
    D_00428300 = id;
    D_004282FC = 0;
    set_resource_translation_context(resource, id);
    D_00427EB8 = 0;
}
static inline void advance_slide(s8 side)
{
    if (D_0057E920[side].step) {
        D_0057E920[side].value += D_0042803C * D_0057E920[side].step;
        if (D_0057E920[side].step > 0.0f) {
            if (D_0057E920[side].value > D_0057E920[side].goal) {
                D_0057E920[side].value = D_0057E920[side].goal;
                D_0057E920[side].step = 0.0f;
            }
        } else if (D_0057E920[side].value < D_0057E920[side].goal) {
            D_0057E920[side].value = D_0057E920[side].goal;
            D_0057E920[side].step = 0.0f;
        }
    }
}
void func_003039A0(Panel *panel)
{
    RenderState state;
    Position position;
    s8 side = panel->side;
    f32 scale;
    s32 i;
    Item *item;

    advance_slide(side);
    load_default_render_state_record(&state);
    state.scale[0] = state.scale[1] = state.scale[2] = D_0057E920[side].value;
    state.position[0] = panel->x;
    state.position[1] = panel->y;
    if (panel->side == 0)
        state.position[0] -= 75.0f;
    else
        state.position[0] -= 520.0f;
    push_render_state_record(&state);
    select_resource(panel->resource, panel->resource_id);
    for (i = 0; i < panel->item_count; i++) {
        item = &panel->items[i];
        if (item->active != 0 && item->visible != 0 && item->frame != 0 && item->icon != 0) {
            vu_clear(&position);
            position.x = item->x;
            position.y = item->y;
            position.z = 2500.0f;
            push_render_state_record(0);
            apply_render_position_vector(&position);
            advance_render_animation_node(item->frame, 1.0f);
            collect_render_queue_records(item->frame);
            advance_render_animation_node(item->icon, 1.0f);
            collect_render_queue_records(item->icon);
            pop_render_state_record();
        }
    }
    pop_render_state_record();
}
