#include "m2c_prelude.h"

void advance_render_animation_node(s32 node, f32 step);
M2C_UNK collect_render_queue_records();
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_state_record();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *D_00428574;

void func_00317C80(u8 *arg0)
{
    void *resource = D_00428574;
    s32 nodes[2] = {0};
    f32 state[22];
    s32 node;
    s32 i;
    s32 *p;
    s32 context;
    nodes[0] = *((s32 *)(arg0 + 0x60));
    nodes[1] = *((s32 *)(arg0 + 0x64));
    context = *((s32 *)(((u8 *)resource) + 0xC));
    D_004282F8 = context;
    D_00428300 = 0x4000;
    D_004282FC = 0;
    set_resource_translation_context(context, 0x4000);
    D_00427EB8 = 0;
    i = 0;
    p = nodes;
    do {
        node = *p;
        if (((void *)node) != 0) {
            load_default_render_state_record(state);
            push_render_state_record(0);
            state[6] = 1.0f;
            state[5] = 1.0f;
            state[4] = 1.0f;
            update_render_state_record(state);
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records(node);
            pop_render_state_record();
        }
        i++;
        p++;
    } while (i < 2);
}
