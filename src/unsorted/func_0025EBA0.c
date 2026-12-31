#include "m2c_prelude.h"

/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_25A130.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: rewritten to match the Greatest Hits release. */
#include "m2c_prelude.h"

typedef struct RenderRecordNode RenderRecordNode;

typedef struct Model {
    u8 unknown_00[0x14];
    void **sources;
} Model;

typedef struct Scene {
    u8 unknown_0000[0x10EC];
    u8 *textures;
    s32 unknown_10F0;
    Model *model;
} Scene;

typedef struct Task Task;

typedef struct Work {
    Task *panel;
    s32 step;
    s32 unknown_08;
    f32 scale;
    u8 unknown_10[0x10];
    s16 left;
    s16 right;
    u8 unknown_24[0x14];
} Work;

typedef struct Panel {
    Work *owner;
    RenderRecordNode *nodes[11];
    RenderRecordNode *left;
    RenderRecordNode *right;
} Panel;

struct Task {
    u8 unknown_00[0x30];

    union {
        Work work;
        Panel panel;
    } data;
};

extern Scene *D_00427A04;
extern u8 D_00543284[];
extern const char D_004224E0[], D_004224F0[];
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern Task *register_tcb(void (*)(), void (*)(), s32, s32, s32, const char *);
extern void *memset(void *, s32, u32);
extern void set_resource_translation_context(u8 *, s32);
extern RenderRecordNode *build_render_node_from_source(void *source, f32 value);
extern s32 find_character_animation_scale_key_index(s32);
extern s32 func_0021EA90(s32);
extern void func_0025A810();
extern void func_00259570();
extern void func_002594E0();

static inline void set_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline RenderRecordNode *build_node(Model *model, s32 index)
{
    /* The self-assignment changes nothing here, but the original's registers
     * only come out with it. */
    model = model;
    return build_render_node_from_source(model->sources[index], 0.0f);
}

static inline s32 get_rank(s32 character)
{
    s32 rank = func_0021EA90(character);

    if (rank == -1)
        rank = 2;
    return rank;
}

s32 func_0025EBA0(s32 left, s32 right)
{
    Scene *scene = D_00427A04;
    Task **current = (Task **)D_00543284;
    Task *task;
    Work *work;
    Panel *panel;
    s32 rank;

    if (*current)
        return 0;
    task = register_tcb(func_0025A810, func_00259570, 0x5410, 0x1000, 0x2000000, D_004224E0);
    *current = task;
    work = &task->data.work;
    memset(work, 0, sizeof(Work));
    work->panel = register_tcb(func_002594E0, 0, 0x3A30, 0x1000, 0x2000008, D_004224F0);
    panel = &work->panel->data.panel;
    memset(panel, 0, sizeof(Panel));
    panel->owner = work;
    work->step = 0;
    work->scale = 100.0f;
    work->left = left;
    work->right = right;
    set_textures(scene->textures, 0x4000000);
    panel->nodes[0] = build_node(scene->model, (find_character_animation_scale_key_index(left) & 1) + 0x18);
    panel->nodes[1] = build_node(scene->model, 0x36);
    panel->nodes[4] = build_node(scene->model, 0x3C);
    panel->nodes[2] = build_node(scene->model, 0x38);
    panel->nodes[3] = build_node(scene->model, 0x3A);
    rank = get_rank(left);
    panel->left = build_node(scene->model,
                             find_character_animation_scale_key_index(left) & 1 ? rank + 0x1D : rank + 0x1A);
    right = get_rank(right);
    panel->right = build_node(
        scene->model, find_character_animation_scale_key_index(left) & 1 ? right + 0x20 : right + 0x23);
    return 1;
}
