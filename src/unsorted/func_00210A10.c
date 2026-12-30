#include "m2c_prelude.h"
#include "vu_inline.h"

extern void save_vu_matrix_and_load_optional(const void *);
extern u8 D_0051E750[];
extern u8 D_0053FB50[];

void func_00210A10(s32 arg0, const f32 *arg1, s32 arg2)
{
    u8 *temp_s1;
    u8 *temp_s1_2;
    u8 *temp_v1;
    switch (arg2) {
    case 0:
        temp_s1 = D_0051E750 + arg0 * 0x2140;
        save_vu_matrix_and_load_optional(temp_s1 + 0x40);
        vu_translate((void *)arg1);
        temp_v1 = temp_s1 + 0x40;
        vu_store_transform(temp_v1);
        vu_restore_transform();
        return;

    case 1:
        temp_s1_2 = D_0053FB50 + arg0 * 0xC0;
        save_vu_matrix_and_load_optional(temp_s1_2 + 0x50);
        vu_translate((void *)arg1);
        vu_store_transform(temp_s1_2 + 0x50);
        vu_restore_transform();
    }
}
