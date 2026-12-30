#include "m2c_prelude.h"

M2C_UNK select_character_transform_matrix_with_vu_save();

void func_001CA7A0(u8 *arg0, s32 arg1) {
    select_character_transform_matrix_with_vu_save(M2C_FIELD(arg0, s32 *, 0x4C), *(s16 *)(arg0 + arg1 * 2));
}
