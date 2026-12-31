#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Position {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Position;

typedef struct Scene {
    Position position;
    u8 unknown_010[0x10];
    Position effect_position;
    u8 unknown_030[0xA0];
    void *textures;
    void *descriptors;
    s32 texture_flags;
    u8 unknown_0DC[0xC4];
    s32 has_effect;
    u8 unknown_1A4[4];
    void *extra;
    u8 unknown_1AC[8];
    void *shadow;
    u8 unknown_1B8[4];
    void *effect;
    u32 flags;
} Scene;

typedef struct Player {
    u8 unknown_000[0x2C];
    u32 flags;
    u8 unknown_030[6];
    s16 state;
    u8 unknown_038;
    s8 is_visible;
    u8 unknown_03A[6];
    void *models[3];
    u8 unknown_04C[0xB4];
    s16 mode;
} Player;

typedef struct Files {
    u8 unknown_000[0x194];
    void *textures;
    void *descriptors;
    s32 texture_flags;
} Files;

typedef struct Set {
    u8 unknown_00[8];
    s32 index;
    u8 unknown_0C[8];
    void *textures[1];
} Set;

typedef struct Stage {
    u8 unknown_00[0x98];
    s32 has_fog;
} Stage;

extern Player *D_00427A54;
extern Files *D_00427A58;
extern Scene *D_00427D24;
extern Stage *D_004279D0;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void func_0020C4E0(void *);
extern void func_0020C220(void *, Position *, s32);
extern void func_002178D0(s32);
extern Set *func_00248190(s32);
extern void func_002C5CC0(void);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void set_resource_translation_context(void *, s32);
extern void set_descriptor_context_pointer(void *);
extern void dispatch_descriptor_record_phase_callbacks(void *);
extern void compose_vu_translation_from_three_axes(f32, f32, f32);

static inline void use_scene_textures(void)
{
    g_mode_render_context_reset_word_00427EB8 = 0;
    if (D_00427D24->textures)
        set_resource_translation_context(D_00427D24->textures, D_00427D24->texture_flags);
}

static inline void use_descriptors(void *descriptors)
{
    if (descriptors)
        set_descriptor_context_pointer(descriptors);
}

static inline void draw_model(void *model)
{
    if (model)
        dispatch_descriptor_record_phase_callbacks(model);
}

static inline void draw_shadow(void)
{
    if (D_00427D24->shadow) {
        func_0020C220(D_00427D24->shadow, &D_00427D24->position, 1);
        dispatch_descriptor_record_phase_callbacks(D_00427D24->shadow);
    }
}

static inline void move_to_scene(void)
{
    if (D_00427D24->flags & 1) {
        Position position;

        vu_clear(&position);
        compose_vu_translation_from_three_axes(position.x, position.y, position.z);
    } else {
        vu_translate(&D_00427D24->position);
    }
}

static inline void draw_player(Player *player, Files *files)
{
    func_0020C4E0(0);
    push_vu_register_state(0);
    use_scene_textures();
    use_descriptors(D_00427D24->descriptors);
    draw_shadow();
    set_resource_translation_context(files->textures, files->texture_flags);
    use_descriptors(files->descriptors);
    move_to_scene();
    draw_model(player->models[0]);
    draw_model(player->models[1]);
    draw_model(player->models[2]);
    pop_vu_register_states(1);
}

static inline void use_textures(void *textures, s32 flags)
{
    g_mode_render_context_reset_word_00427EB8 = 0;
    set_resource_translation_context(textures, flags);
}

static inline void draw_extra(void)
{
    if (D_00427D24->extra) {
        Set *set = func_00248190(0);

        use_textures(set->textures[set->index], 0x3004000);
        func_0020C4E0(0);
        push_vu_register_state(0);
        vu_translate(&D_00427D24->position);
        dispatch_descriptor_record_phase_callbacks(D_00427D24->extra);
        pop_vu_register_states(1);
    }
}

static inline void draw_effect(void)
{
    if (D_004279D0->has_fog)
        func_002178D0(0x400);
    use_scene_textures();
    if (D_00427D24->has_effect) {
        push_vu_register_state((void *)D_00427D24->has_effect);
        vu_translate(&D_00427D24->effect_position);
        func_0020C4E0(0);
        draw_model(D_00427D24->effect);
        pop_vu_register_states(1);
    }
}

void func_002C7560(void)
{
    Player *player = D_00427A54;
    Files *files = D_00427A58;

    if (player->flags & 1)
        return;
    if (player->mode != 1)
        return;
    if (player->state != 14) {
        if (!player->is_visible)
            return;
        draw_player(player, files);
    } else {
        func_002C5CC0();
    }
    if (D_00427D24->flags & 2) {
        draw_extra();
        draw_effect();
    }
}
