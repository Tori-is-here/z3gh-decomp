#include "m2c_prelude.h"
#include "vu_inline.h"

typedef f32 Vector[4];

typedef struct Files {
    u8 unknown_00[8];
    s32 current;
    u8 unknown_0C[8];
    void *textures[1];
} Files;

typedef struct Bank {
    u8 unknown_00[0x30];
    void *effects;
    u8 unknown_34[0x44C];
} Bank;

typedef struct Banks {
    u8 unknown_00[0x10];
    Bank banks[2];
} Banks;

typedef struct Character {
    u8 unknown_0000[0x650];
    Vector position;
    u8 unknown_0660[0x19D0];
} Character;

typedef struct Render {
    u8 unknown_000[0x60];
    f32 matrix[4][4];
    u8 unknown_0A0[0x1C4];
    f32 *camera;
    u8 unknown_268[0x5C8];
    Character characters[2];
} Render;

extern Banks *D_00427A5C;
extern Render *g_render_data_base;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern Files *func_00248190(s32);
extern void set_resource_translation_context(void *, s32);
extern f32 scale_normalize_xyz_copy_and_return_length(void *, const void *, f32);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void copy_vu_matrix_stack_top_or_load(void *);
extern void func_0020C410(void *);
extern void func_0020C300(void);
extern void dispatch_descriptor_record_phase_callbacks(void *);

static inline void use_textures(void *textures, s32 flags)
{
    g_mode_render_context_reset_word_00427EB8 = 0;
    set_resource_translation_context(textures, flags);
}

static inline void subtract(void *dst, void *a, void *b)
{
    vu_subtract(dst, a, b);
}

/* Draws the effects of both sides a little nearer to the camera than the characters stand. */
void func_00248640(void)
{
    s32 side;

    for (side = 0; side < 2; side++) {
        Bank *bank = &D_00427A5C->banks[side];

        if (bank->effects != 0) {
            Files *files = func_00248190(side);
            Character *character;
            Render *render;
            Vector view;
            Vector place;
            Vector direction;

            use_textures(files->textures[files->current], 0x3004000 + side * 0x600);
            character = &g_render_data_base->characters[side];
            subtract(direction, g_render_data_base->camera, character->position);
            scale_normalize_xyz_copy_and_return_length(direction, direction, -2.0f);
            {
                void *out = place;
                void *from = character->position;
                void *offset = direction;

                vu_add(out, from, offset);
            }
            push_vu_register_state(0);
            render = g_render_data_base;
            vu_load_transform(render->matrix);
            subtract(view, render->camera, place);
            func_0020C410(view);
            copy_vu_matrix_stack_top_or_load(0);
            vu_translate(place);
            dispatch_descriptor_record_phase_callbacks(bank->effects);
            pop_vu_register_states(1);
            func_0020C300();
        }
    }
}
