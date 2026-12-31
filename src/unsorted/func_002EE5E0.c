#include "m2c_prelude.h"
#include "vu_inline.h"
#include "vector4.h"

typedef struct Card {
    s32 unknown_00;
    s32 angle;
    s16 face;
    s16 unknown_0A;
} Card;

typedef struct Files {
    u8 unknown_000[0x30];
    Card cards[18];
    s32 unknown_108;
    s32 angle;
} Files;

typedef struct Position {
    f32 x, y, z, w;
} Position;

extern u8 g_mode_vu_render_state_context_003A7000[];
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void compose_vu_translation_from_three_axes(f32, f32, f32);
extern void func_0013BFB0(s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern void func_002EDF80(Files *, s16);
extern void func_002EE440(Files *, s16);

void func_002EE5E0(Files *files, s16 index)
{
    Card *card = &files->cards[index];
    Position position;
    Vector4 scale = {1.0f, 1.0f, 1.0f, 1.0f};

    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    compose_vu_translation_from_three_axes(0.0f, 460.0f, -4000.0f);
    func_0013BFB0(0x1600);
    rotate_loaded_vu_matrix_pair_about_y(card->angle - files->angle);
    compose_vu_translation_from_three_axes(0.0f, 0.0f, 1360.0f);
    vu_store_position(&position);
    position.z += 4000.0f;
    position.z *= 2.0f;
    position.z -= 4000.0f;
    vu_load_transform(g_mode_vu_render_state_context_003A7000);
    vu_load_position(&position);
    func_002EDF80(files, card->face);
    position.z += 1.0f;
    vu_load_transform(g_mode_vu_render_state_context_003A7000);
    vu_load_position(&position);
    func_002EE440(files, card->face);
    pop_vu_register_states(1);
}
