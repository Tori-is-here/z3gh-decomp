#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct ViewChannelSample ViewChannelSample;
void func_0012EB40(f32, ViewChannelSample *, s32, s32);
void add_xyz_vector_to_adjacent_pair(void *, void *);
void pop_vu_register_states(s32);
void push_vu_register_state(void *);
void rotate_loaded_vu_matrix_pair_about_y(s32);
extern u8 g_mode_vu_render_state_context_003A7000[];
extern u8 *D_00428160;

void func_001A77F0(void)
{
    f32 b;
    u8 *p;
    u8 *pair;
    u8 *state;
    p = D_00428160 + 0xA0;
    b = *((f32 *)(D_00428160 + 0x240));
    pair = p + 0xB0;
    state = p + 0x160;
    if (!(*((f32 *)(D_00428160 + 0x1DC)) <= b)) {
        if (*((s32 *)(state + 0x30)) & 4) {
            *((f32 *)(p + 0x13C)) = *((f32 *)(p + 0x13C)) - b;
        } else {
            *((f32 *)(p + 0x13C)) = b;
        }
    }
    func_0012EB40(*((f32 *)(p + 0x13C)), (ViewChannelSample *)pair, *((s32 *)(state + 0x34)),
                 *((s32 *)(state + 0x38)));
    if (*((s32 *)(state + 0x30)) & 8) {
        push_vu_register_state(g_mode_vu_render_state_context_003A7000);
        rotate_loaded_vu_matrix_pair_about_y(65536.0f * (*((f32 *)(state + 0x4C)) / 360.0f));
        vu_transform_direction(pair, pair);
        vu_transform_direction(pair + 0x10, pair + 0x10);
        pop_vu_register_states(1);
    }
    add_xyz_vector_to_adjacent_pair(pair, state + 0x10);
}
