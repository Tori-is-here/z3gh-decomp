#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK save_vu_matrix_and_load_optional();
extern M2C_UNK D_0051E750[];

void func_00210EC0(s32 arg0, s32 arg1)
{
    u8 *temp_s1;
    u8 *temp_v1;
    temp_s1 = ((u8 *)D_0051E750) + arg0 * 0x2140;
    save_vu_matrix_and_load_optional(temp_s1 + 0x40);
    vu_load_position((void *)arg1);
    vu_copy(temp_s1, (void *)arg1);
    temp_v1 = temp_s1 + 0x40;
    vu_store_transform(temp_v1);
    vu_restore_transform();
}
