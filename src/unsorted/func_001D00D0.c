#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Node {
    u8 unknown_00[0x50];
    f32 position[4];
} Node;

typedef struct Model {
    u8 unknown_000[8];
    Node *nodes[0x101];
    s32 root;
} Model;

typedef struct Actor {
    u8 unknown_0000[0x40];
    f32 position[4];
    u8 unknown_0050[0xB38];
    Model *model;
    u8 unknown_0B8C[0x7C8];
    struct Actor *opponent;
    u8 unknown_1358[0x44C];
    s32 angle;
} Actor;

typedef struct Scene {
    u8 unknown_0000[0x8974];
    Actor *actors[2];
} Scene;

typedef struct Arguments {
    f32 angle;
    s32 flags;
    s32 actor;
} Arguments;

typedef struct Command {
    u8 unknown_00[0x2C];
    Arguments *arguments;
} Command;

extern Scene *g_render_data_base;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void apply_character_animation_constraint_transform(Actor *, s32);
extern void initialize_identity_matrix(void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void save_vu_matrix_and_load_optional(void *);
extern void update_character_animation_heading(f32, Actor *, s32);

static inline Node *get_root(Model *model)
{
    if (model->root < 0)
        return 0;
    return model->nodes[model->root];
}

static inline f32 get_float(Command *command)
{
    return command->arguments->angle;
}

static inline void rotate(void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddz.xyz vf1, vf30, vf1z
        sqc2 vf1, 0(dst)
    }
}

static inline void subtract(void *a, void *b, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

/* Script command: turns a character to an angle, or by an angle around its own middle. */
s32 func_001D00D0(void *script, Command *command)
{
    f32 turned[4];
    f32 center[4];
    s32 flags = command->arguments->flags;
    s32 angle = command->arguments->actor;
    Actor *actor = g_render_data_base->actors[angle];

    angle = get_float(command) / 360.0f * 65536.0f;

    switch (flags & 0xF0000) {
    case 0:
    case 0x10000:
        actor->angle = angle;
        break;
    case 0x20000: {
        f32 *position = (f32 *)((s32)get_root(actor->model) + 0x50);

        save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
        rotate_loaded_vu_matrix_pair_about_y(actor->angle);
        rotate(position, center);
        initialize_identity_matrix(0);
        rotate_loaded_vu_matrix_pair_about_y(angle);
        rotate(center, turned);
        subtract(turned, center, turned);
        vu_restore_transform();
        subtract(actor->position, turned, actor->position);
        actor->angle = (actor->angle + angle) & 0xFFFF;
        break;
    }
    case 0x30000:
        actor->angle = (actor->opponent->angle + angle) & 0xFFFF;
        break;
    }
    apply_character_animation_constraint_transform(actor, -1);
    update_character_animation_heading(0.0f, actor, 0);
    return 1;
}
