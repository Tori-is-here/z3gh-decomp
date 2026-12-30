#include "m2c_prelude.h"
#include "vu_inline.h"

M2C_UNK func_0013BD60();
M2C_UNK save_vu_matrix_and_load_optional();
extern M2C_UNK D_0051E750[];
extern M2C_UNK D_0053FB50[];

void func_00210930(s32 arg0, s32 arg1, s32 arg2)
{
    u8 *temp_s1;
    u8 *temp_s1_2;
    u8 *temp_v1;
    u8 *temp_v1_2;
    switch (arg2) {
    case 0:
        temp_s1 = ((u8 *)D_0051E750) + arg0 * 0x2140;
        save_vu_matrix_and_load_optional(temp_s1 + 0x40);
        func_0013BD60(arg1);
        temp_v1 = temp_s1 + 0x40;
        vu_store_transform(temp_v1);
        vu_restore_transform();
        return;

    case 1:
        temp_s1_2 = ((u8 *)D_0053FB50) + arg0 * 0xC0;
        save_vu_matrix_and_load_optional(temp_s1_2 + 0x50);
        func_0013BD60(arg1);
        temp_v1_2 = temp_s1_2 + 0x50;
        vu_store_transform(temp_v1_2);
        vu_restore_transform();
    }
}
