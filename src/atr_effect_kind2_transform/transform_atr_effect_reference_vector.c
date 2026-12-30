#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK save_vu_matrix_and_load_optional();
M2C_UNK transform_vectors_with_vu_matrix();

void transform_atr_effect_reference_vector(s32 arg0, s32 arg1, u8 *arg2, s32 arg3)
{
    u8 sp50[64];
    save_vu_matrix_and_load_optional(arg2);
    transform_vectors_with_vu_matrix(M2C_FIELD(M2C_FIELD(arg2, u8 **, 0xB88), s32 *, 0x408) + (arg3 << 6));
    vu_store_transform(&sp50);
    vu_restore_transform();
    push_vu_register_state(0);
    transform_vectors_with_vu_matrix(&sp50);
    vu_transform_point((void *)arg0, (void *)arg1);
    pop_vu_register_states(1);
}
