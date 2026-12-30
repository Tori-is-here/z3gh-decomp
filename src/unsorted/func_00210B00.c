#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 D_0051E750[];
void save_vu_matrix_and_load_optional(void *);
void transform_vectors_with_vu_matrix(void *);

void func_00210B00(s32 arg0, void *arg1, s32 arg2)
{
    u8 *temp_s2;
    u8 *temp_v1;
    temp_s2 = D_0051E750 + arg0 * 0x2140;
    save_vu_matrix_and_load_optional(*((void **)(((u8 *)arg1) + 0x568)));
    transform_vectors_with_vu_matrix(*((u8 **)(((u8 *)(*((void **)(((u8 *)arg1) + 0x538)))) + 0x408)) +
                                     (arg2 << 6));
    temp_v1 = ((u8 *)temp_s2) + 0x40;
    vu_store_transform(temp_v1);
    vu_restore_transform();
}
