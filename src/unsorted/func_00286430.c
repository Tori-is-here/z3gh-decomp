#include "m2c_prelude.h"
typedef struct RenderRecordNode RenderRecordNode;
typedef struct CollectRenderNode CollectRenderNode;
typedef struct { u8 pad[28]; void **records; } RenderBank;
typedef struct { u8 pad[8]; RenderBank *bank; u8 *translation; } RenderAssets;
typedef struct {
    u8 pad0[4];
    s8 style, pad5, value, previous;
    u8 pad8[0x28];
    RenderRecordNode *mark_one, *mark_seven, *pad38, *mark_three;
    RenderRecordNode *markers[7];
} MenuMarks;
extern RenderAssets *g_mode_reset_word_004283BC;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(CollectRenderNode *, s32);
extern RenderRecordNode *acquire_render_record_node(void *, f32);

void func_00286430(MenuMarks *menu)
{
    RenderAssets *assets = g_mode_reset_word_004283BC;
    s16 selection = 64;
    s32 i;
    RenderRecordNode *result;
    u8 *resource;
    if (menu->value != 3)
        selection++;
    resource = assets->translation;
    D_004282F8 = resource;
    D_00428300 = 0x6000;
    D_004282FC = 0;
    set_resource_translation_context(resource, 0x6000);
    D_00427EB8 = 0;
    if (menu->previous == 3 || menu->value == 3) {
        if (menu->mark_three != 0)
            collect_render_node_graph((CollectRenderNode *)menu->mark_three, 1);
        menu->mark_three = acquire_render_record_node(assets->bank->records[selection], 0.0f);
    }
    selection = (menu->style != 0) ? (50) : (44);
    if (menu->previous == 1) {
        if (menu->mark_one != 0)
            collect_render_node_graph((CollectRenderNode *)menu->mark_one, 1);
        menu->mark_one = acquire_render_record_node(assets->bank->records[selection], 0.0f);
    } else if (menu->value == 1) {
        if (menu->mark_one != 0)
            collect_render_node_graph((CollectRenderNode *)menu->mark_one, 1);
        menu->mark_one = acquire_render_record_node(assets->bank->records[selection + 2], 0.0f);
    }
    selection = (menu->style != 0) ? (53) : (47);
    if (menu->previous == 7) {
        if (menu->mark_seven != 0)
            collect_render_node_graph((CollectRenderNode *)menu->mark_seven, 1);
        menu->mark_seven = acquire_render_record_node(assets->bank->records[selection], 0.0f);
    } else if (menu->value == 7) {
        if (menu->mark_seven != 0)
            collect_render_node_graph((CollectRenderNode *)menu->mark_seven, 1);
        menu->mark_seven = acquire_render_record_node(assets->bank->records[selection + 2], 0.0f);
    }
    for (i = 0; i < 7; ++i) {
        if (menu->markers[i] != 0)
            collect_render_node_graph((CollectRenderNode *)menu->markers[i], 1);
        if (menu->value > i) {
            s32 idx = menu->value + 22;
            resource = assets->bank->records[idx];
            result = acquire_render_record_node(resource, 0.0f);
        } else {
            result = 0;
        }
        menu->markers[i] = result;
    }

    menu->previous = menu->value;
}
