#include "m2c_prelude.h"
M2C_UNK func_001305F0();
M2C_UNK build_transform_scene_matrix_vectors();
M2C_UNK copy_global_render_float_quad();
M2C_UNK initialize_identity_matrix();
M2C_UNK pop_vu_register_states();
M2C_UNK process_transform_matrix_descriptor();
M2C_UNK push_vu_register_state();
M2C_UNK set_render_context_mode();
M2C_UNK set_resource_translation_context();
M2C_UNK update_render_context_slot();
M2C_UNK update_render_state_words();
M2C_UNK write_render_scaled_basis();
extern f32 D_003A7130[], D_003A7134[], D_003A7138[], D_003A713C[];
extern M2C_UNK D_00427CE8;
extern s32 D_00427EB8;
extern u8 D_00560150[], D_00571530[], D_00571570[], D_005715A0[];
s32 func_002B50F0(u8 *arg0, u8 *arg1)
{
    f32 vec[5];
    u8 *p;
    s32 i;
    u8 *matrix;
    s8 mode;
    p = D_00560150 + *(*((s32 **)arg0)) * 0x8380 + *((s8 *)(arg0 + 0x28)) * 0x20E0;
    if (((void *)(*((s32 *)p))) == 0 && *((s32 *)(p + 4)) == 0) {
        *((void **)arg1) = &D_00427CE8;
        *((s32 *)(arg1 + 4)) = 0;
        return 5;
    }
    if (*((s32 *)(p + 0x38)) == 0)
        return 0;
    if (*((s8 *)(p + 0x20A1)))
        func_001305F0();
    push_vu_register_state(0);
    initialize_identity_matrix(0);
    if (*((f32 *)(p + 0x2094)) != 0.0f) {
        vec[0] = *D_003A7130;
        vec[1] = *D_003A7134;
        vec[2] = *D_003A7138;
        vec[3] = *D_003A713C;
        vec[4] = *((f32 *)(p + 0x2094));
        build_transform_scene_matrix_vectors(D_00571530, vec, 0);
        set_render_context_mode(1);
        write_render_scaled_basis(D_00571530, D_00571570, D_005715A0);
        matrix = D_00571530;
        i = 0;
        do {
            update_render_context_slot(i, 1, matrix, matrix + 0x40);
            i++;
            matrix += 0x10;
        } while (i < 4);
    }
    mode = *(p + 0x20A3);
    if (mode == 1) {
        update_render_state_words(0x700, 0, 0, 0x200, 0);
        copy_global_render_float_quad(p + 0x20B0);
    } else if (mode == 2) {
        update_render_state_words(0x700, 0, 0, 0x300, 0);
        copy_global_render_float_quad(p + 0x20B0);
    }
    D_00427EB8 = *((s32 *)(p + 0x2098));
    if (*((s32 *)(p + 0x24))) {
        set_resource_translation_context(*((s32 *)(p + 0x24)), *((s32 *)(p + 0x209C)));
    }
    process_transform_matrix_descriptor(*((s32 *)(p + 0x38)));
    if (*((s8 *)(p + 0x20A3)))
        update_render_state_words(0, 0x700, 0, 0, 0);
    pop_vu_register_states(1);
    return 0;
}
