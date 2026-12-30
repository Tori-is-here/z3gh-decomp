#include "m2c_prelude.h"

#include "vu_matrix_state.h"
#include "vector_math.h"
#include "vu_inline.h"
extern u8 D_0051E750[];

void func_00213AF0(u8 *arg0)
{
    f32 sp30[4] __attribute__((aligned(16)));
    u8 *temp_s0;
    u8 *temp_s1;
    const f32 *source;
    temp_s0 = arg0 + 0x20;
    source = (const f32 *)(temp_s0 + 0x10);
    scale_normalize_xyz_copy_and_return_length(sp30, source, *((const f32 *)(temp_s0 + 0x30)));
    vu_add(temp_s0, temp_s0, sp30);
    temp_s1 = D_0051E750 + *((const s16 *)(temp_s0 + 0x46)) * 0x2140 + 0x40;
    save_vu_matrix_and_load_optional(temp_s1);
    vu_load_position(temp_s0);
    vu_store_transform(temp_s1);
    vu_restore_transform();
}
