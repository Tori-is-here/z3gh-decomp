#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x30];
    u8 *model;
} Node;

typedef struct Table {
    u8 unknown_00[0x14];
    void **sources;
    u8 unknown_18[4];
    void **records;
} Table;

typedef struct Scene {
    u8 unknown_0000[0x10EC];
    u8 *textures;
    u8 unknown_10F0[4];
    Table *table;
} Scene;

typedef struct Window {
    struct Task *task;
    u8 unknown_04[8];
    f32 unknown_0C;
    f32 unknown_10;
    s32 colors[5];
    u8 unknown_28[0xC];
    s32 character;
} Window;

typedef struct Nodes {
    Window *window;
    Node *frame;
    Node *portrait;
    Node *title;
    u8 unknown_10[0x14];
    Node *cursor;
} Nodes;

typedef struct Task {
    u8 unknown_00[0x30];

    union {
        Window window;
        Nodes nodes;
    } work;
} Task;

extern Scene *D_00427A04;
extern u8 D_00543278[];
extern u32 D_00427FDC;
extern const char D_00422540[], D_00422550[];
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void *memset(void *, s32, u32);
extern Task *register_tcb(void *, void *, s32, s32, s32, const char *);
extern void set_resource_translation_context(u8 *, s32);
extern Node *build_render_node_from_source(void *, f32);
extern Node *acquire_render_record_node(void *, f32);
extern s32 find_character_animation_scale_key_index(s32);
extern void func_00258F00(u8 *, s32);
extern void func_0025E140(), func_0025D6D0(), func_0025D590();

static inline void use_textures(u8 *textures, s32 context)
{
    D_004282F8 = textures;
    D_00428300 = context;
    D_004282FC = 0;
    set_resource_translation_context(textures, context);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

s32 func_0025F450(s32 character)
{
    Scene *scene = D_00427A04;
    Task **slot = (Task **)D_00543278;
    Window *window;
    Nodes *nodes;

    if (*slot != 0)
        return 0;
    *slot = register_tcb(func_0025E140, func_0025D6D0, 0x5410, 0x1000, 0x2000000, D_00422540);
    window = &(*slot)->work.window;
    memset(window, 0, D_00427FDC);
    window->unknown_0C = 30.0f;
    window->unknown_10 = 120.0f;
    window->character = character;
    window->colors[0] = 8;
    window->colors[1] = 8;
    window->colors[2] = 8;
    window->colors[3] = 8;
    window->colors[4] = 8;
    window->task = register_tcb(func_0025D590, 0, 0x3A30, 0x1000, 0x2000008, D_00422550);
    nodes = &window->task->work.nodes;
    memset(nodes, 0, D_00427FDC);
    nodes->window = window;
    use_textures(scene->textures, 0x4000000);
    nodes->frame = build_render_node_from_source(scene->table->sources[2], 0.0f);
    find_character_animation_scale_key_index(window->character);
    nodes->portrait = acquire_render_record_node(scene->table->records[14], 0.0f);
    func_00258F00(nodes->portrait->model, window->character);
    nodes->title = build_render_node_from_source(scene->table->sources[22], 0.0f);
    nodes->cursor = build_render_node_from_source(scene->table->sources[8], 0.0f);
    return 1;
}
