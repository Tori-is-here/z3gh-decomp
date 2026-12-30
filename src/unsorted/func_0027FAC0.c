#include "m2c_prelude.h"

typedef struct Model { u8 unknown_00[0x1C]; void **records; } Model;
typedef struct Work { u8 unknown_00[8]; Model *model; u8 *resource; } Work;
typedef struct Panel { u8 unknown_00[7]; u8 mode; u8 number; u8 unknown_09[0x2F]; void *nodes[3]; void *digit; void *last; } Panel;
extern Work *g_mode_reset_word_004283B0;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(void *, s32);
extern void *acquire_render_record_node(void *, f32);
static inline void use_resource(u8 *resource, s32 flags)
{
    D_004282F8 = resource;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(resource, flags);
    D_00427EB8 = 0;
}
void func_0027FAC0(Panel *panel)
{
    Work *work = g_mode_reset_word_004283B0;
    s16 first[9] = {15, 16, 17, 18, 19, 20, 21, 22, 23};
    s16 second[3] = {28, 16, 27};
    void **nodes[4] = {&panel->nodes[0], &panel->nodes[1], &panel->nodes[2], &panel->last};
    s16 records[4][2] = {{0, 3}, {6, 9}, {35, 39}, {29, 32}};
    s32 i;
    s16 record;

    use_resource(work->resource, 0x3000);
    for (i = 0; i < 4; i++) {
        if (*nodes[i])
            collect_render_node_graph(*nodes[i], 1);
        *nodes[i] = acquire_render_record_node(work->model->records[records[i][panel->mode]], 0.0f);
    }
    if (panel->mode)
        record = second[panel->number];
    else
        record = first[panel->number];
    panel->digit = acquire_render_record_node(work->model->records[record], 0.0f);
}
