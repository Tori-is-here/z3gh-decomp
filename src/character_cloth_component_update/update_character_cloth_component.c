#include "m2c_prelude.h"
#include "vu_inline.h"
void copy_vu_matrix_stack_top_or_load(const void *);
f32 get_render_scalar_value(void);
f32 get_shared_render_aux_scalar(void);
u8 *get_shared_render_aux_vector(void);
void invert_affine_matrix_or_current_vu_transform(const void *);
s32 is_render_feature_bit_0_set(void);
s32 pop_vu_register_states(u32);
s32 push_vu_register_state(const void *);
void select_character_transform_matrix(s32,s32);
void simulate_character_cloth_grid(void *);
void transform_vectors_with_vu_matrix(const void *);
typedef struct MatrixBinding {s32 index;u8 *destination;} MatrixBinding;
typedef struct ClothComponent {
    u8 *cloth; u8 *rows; MatrixBinding bindings[8]; s32 binding_count; s32 transform_index;
    u8 pad50[4]; s32 index0; u8 *source0; s32 index1; u8 *source1;
    s32 row_count; u8 *vertices; u8 *model;
} ClothComponent;
void update_character_cloth_component(ClothComponent *p)
{
    u8 *cloth;
    u8 *model;
    u8 *second_model;
    u8 *base;
    u8 *final_model;
    s32 i;
    s32 j;
    if (p && !is_render_feature_bit_0_set()) {
        cloth = p->cloth;
        model = p->model;
        push_vu_register_state(0);
        i = 0;
        while (i < p->binding_count) {
            {
                s32 index = p->bindings[(u32)i].index;
                transform_vectors_with_vu_matrix(*((u8 **)(model + 0x408)) + index * 64);
                {
                    u8 *dst = p->bindings[(u32)i].destination;
                    vu_store_position(dst);
                }
                copy_vu_matrix_stack_top_or_load(0);
            }
            i++;
        }

        pop_vu_register_states(1);
        base = p->vertices + 0xc0;
        second_model = p->model;
        push_vu_register_state(0);
        for (j = 0; j < p->row_count; j++) {
            u8 *rows = p->rows;
            u32 row_address = ((u32)j) * 64u + ((u32)rows);
            select_character_transform_matrix((s32)second_model, *((s32 *)(((u8 *)row_address) + 0x38)));
            {
                u8 *src = base + j * 32u + 0x10;
                u8 *dst = p->rows + ((u32)j) * 64u;
                vu_transform_point(dst, src);
            }
            copy_vu_matrix_stack_top_or_load(0);
        }

        pop_vu_register_states(1);
        *((f32 *)(cloth + 0x74)) = get_shared_render_aux_scalar();
        {
            u8 *src = get_shared_render_aux_vector();
            u8 *dst = cloth + 0x10;
            vu_copy(dst, src);
        }
        {
            f32 value = get_render_scalar_value();
            *((f32 *)(cloth + 0x70)) = value;
            if (!(value <= 0.0f)) {
                simulate_character_cloth_grid(cloth);
                final_model = p->model;
                push_vu_register_state(0);
                transform_vectors_with_vu_matrix(*((u8 **)(final_model + 0x408)) + p->transform_index * 64);
                invert_affine_matrix_or_current_vu_transform(0);
                {
                    u8 *table = *((u8 **)(final_model + 4));
                    const u8 *src;
                    s32 index;
                    u8 *dst;
                    src = p->source0;
                    dst = *((u8 **)(table + 0x14)) + p->index0 * 80 + 16;
                    vu_transform_point(dst, (void *)src);
                }
                {
                    u8 *table = *((u8 **)(final_model + 4));
                    const u8 *src;
                    s32 index;
                    u8 *dst;
                    src = p->source1;
                    dst = *((u8 **)(table + 0x14)) + p->index1 * 80 + 16;
                    vu_transform_point(dst, (void *)src);
                }
                pop_vu_register_states(1);
            }
        }
    }
}
