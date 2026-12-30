#include "m2c_prelude.h"
#include "vu_inline.h"

extern const u8 g_mode_vu_render_state_context_003A7000[];
extern void save_vu_matrix_and_load_optional(const void *);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void install_character_transform_resource_context(u8 *);
extern void apply_masked_motion_matrix_offsets(void *, u32);

void set_character_animation_transform(u8 *state)
{
    u8 *resource = *((u8 **)(state + 0xb88));
    s32 selected = *((s32 *)(resource + 0x40c));
    u8 *matrix;
    f32 *offset;
    f32 transformed[4];
    u32 flags;
    if (selected < 0)
        matrix = 0;
    else
        matrix = ((u8 **)(resource + 8))[selected];
    offset = (f32 *)(matrix + 0x50u);
    save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
    rotate_loaded_vu_matrix_pair_about_y(*((s32 *)(state + 0x17a4)));
    {
        f32 *target;
        vu_transform_direction(transformed, offset);
        vu_restore_transform();
    }
    if (*((u32 *)(state + 0x1868)) & 1) {
        *((f32 *)(state + 0x40)) += transformed[0];
        *((f32 *)(state + 0x48)) += transformed[2];
        offset[0] = 0.0f;
        offset[2] = 0.0f;
    }
    if (*((u32 *)(state + 0x1868)) & 2) {
        *((f32 *)(state + 0x44)) += transformed[1];
        offset[1] = 0.0f;
    }
    flags = *((u32 *)(state + 0x1868));
    if (flags & 4) {
        *((f32 *)(state + 0x44)) += transformed[1];
        offset[1] -= transformed[1];
    } else if (flags & 8) {
        offset[1] = (*((f32 **)(state + 0xbb4)))[3];
    }
    save_vu_matrix_and_load_optional(matrix);
    vu_load_position(offset);
    vu_store_transform(matrix);
    vu_restore_transform();
    install_character_transform_resource_context(resource);
    apply_masked_motion_matrix_offsets(state + 0x650, 0xffffffffu);
    {
        u8 *target = state + 0x80;
        u8 *source = state + 0x650;
        vu_copy(target, source);
    }
    *((f32 *)(state + 0x84)) += *(*((f32 **)(state + 0xb94)));
    {
        u8 *target = state + 0x60;
        u8 *source = state + 0x650;
        vu_copy(target, source);
    }
    if (!(*((s8 *)(state + 0x1ff9)))) {
        *((f32 *)(state + 0x64)) = *((f32 *)(state + 0x44));
        goto clear_flags;
    }
    *((f32 *)(state + 0x64)) = *((f32 *)(state + 0x44)) + *(*((f32 **)(state + 0xb94)));
clear_flags:
    *((u32 *)(state + 0x1868)) = 0;
}
