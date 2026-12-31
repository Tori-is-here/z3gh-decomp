#include "m2c_prelude.h"
typedef void (*Callback)(void *);
typedef struct Panel {
    s16 state;
    s16 unknown_02;
    s16 next_state;
    u8 unknown_06[5];
    s8 side;
    u8 unknown_0C[0x10];
    f32 time;
    u8 unknown_20[0x40];
    void *left;
    void *right;
    void *extra;
} Panel;
typedef struct Task { u8 unknown_00[0x1C]; Callback next; u8 unknown_20[0x10]; Panel *panel; } Task;
typedef struct Archive { u8 unknown_00[0x14]; s32 *nodes; } Archive;
typedef struct Resources { u8 unknown_00[8]; Archive *archive; void *data; } Resources;
typedef struct Indices { s16 left[2]; s16 right[2]; } Indices;
extern Resources *D_00428574;
extern void *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_00427EB8;
extern f32 D_004960D0[];
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void set_resource_translation_context(void *, s32);
extern void collect_render_node_graph(void *, s32);
extern void *build_render_node_from_source(s32, f32);
extern void func_00318570(void *);
static inline void select_resources(void *data, s32 base)
{
    D_004282F8 = data;
    D_00428300 = base;
    D_004282FC = 0;
    set_resource_translation_context(data, base);
    D_00427EB8 = 0;
}
static inline Callback check_callback(Callback callback)
{
    return callback == 0 ? 0 : callback;
}
static inline void build_nodes(void *owner, Resources *resources)
{
    Panel *panel = owner;
    s16 nodes[2][2] = {{2, 10}, {12, 13}};

    if (panel->left != 0)
        collect_render_node_graph(panel->left, 1);
    panel->left = build_render_node_from_source(resources->archive->nodes[nodes[0][panel->side]], 0.0f);
    if (panel->right != 0)
        collect_render_node_graph(panel->right, 1);
    panel->right = build_render_node_from_source(resources->archive->nodes[nodes[1][panel->side]], 0.0f);
}
void func_00318FC0(Task *task)
{
    Panel *panel = task->panel;
    Resources *resources;

    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, 0x16, 0);
    resources = D_00428574;
    select_resources(resources->data, 0x4000);
    build_nodes(panel, resources);
    if (panel->extra != 0) {
        collect_render_node_graph(panel->extra, 1);
        panel->extra = 0;
    }
    panel->time = 60.0f;
    panel->state = 6;
    panel->next_state = 4;
    task->next = check_callback(func_00318570);
}
