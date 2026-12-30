#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK install_character_transform_resource_context();
M2C_UNK pop_vu_register_states();
M2C_UNK push_vu_register_state();
M2C_UNK save_vu_matrix_and_load_optional();
extern M2C_UNK D_0051E750[];

void func_00210410(s32 arg0, s32 arg1)
{
    u8 *temp_s1;
    u8 *temp_v0;
    s8 *new_var;
    temp_s1 = (new_var = D_0051E750) + arg0 * 0x2140;
    if (*((u8 **)(temp_s1 + 0x9C)) != 0) {
        push_vu_register_state(0, arg0 * 0x84);
        new_var = temp_s1;
        install_character_transform_resource_context(*((u8 **)(new_var + 0x9C)));
        temp_v0 = *((u8 **)(new_var + 0x9C));
        save_vu_matrix_and_load_optional(*((s32 *)(temp_v0 + 0x408)) + (*((s32 *)(temp_v0 + 0x40C)) << 6));
        vu_store_position((void *)arg1);
        vu_add((void *)arg1, (void *)arg1, temp_s1);
        vu_restore_transform();
        pop_vu_register_states(1);
    }
}
