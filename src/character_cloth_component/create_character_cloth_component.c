#include "m2c_prelude.h"

u8 * allocate_pool_block();
s32 character_cloth_grid_storage_size();
u8 * initialize_character_cloth_grid();
M2C_UNK memset_00125858();
extern M2C_UNK D_00420980[];

u8 *create_character_cloth_component(u8 *arg0)
{
    u8 *obj;
    s32 size;
    u8 *g;
    s32 i;
    f32 f;
    if (arg0 == 0) {
        return 0;
    }
    size =
        character_cloth_grid_storage_size(*((s16 *)(arg0 + 6)), *((s32 *)(arg0 + 8)), *((s16 *)(arg0 + 4))) +
        0x80;
    obj = allocate_pool_block(size, 1, D_00420980, 0x84);
    memset_00125858(obj, 0, size);
    *((u8 **)(obj + 0x68)) = arg0;
    *((u8 **)obj) = initialize_character_cloth_grid(*((s16 *)(arg0 + 6)), *((s32 *)(arg0 + 8)),
                                                    *((s16 *)(arg0 + 4)), obj + 0x80);
    *((s32 *)(obj + 4)) = *((s32 *)(*((u8 **)obj) + 0x7C));
    *((s32 *)(obj + 0x64)) = *((s16 *)(arg0 + 4));
    *((s32 *)(obj + 0x48)) = *((s16 *)(arg0 + 6));
    g = *((u8 **)obj);
    *((s32 *)(g + 0x60)) = *((s16 *)arg0);
    *((s32 *)(g + 0x64)) = *((s16 *)(arg0 + 2));
    *((f32 *)(g + 0x40)) = *((f32 *)(arg0 + 0x10));
    *((f32 *)(g + 0x44)) = *((f32 *)(arg0 + 0x14));
    *((f32 *)(g + 0x48)) = *((f32 *)(arg0 + 0x18));
    *((f32 *)(g + 0x4C)) = *((f32 *)(arg0 + 0x1C));
    *((s16 *)(g + 0x68)) = *((s32 *)(arg0 + 0xC));
    *((f32 *)g) = 0.0f;
    *((f32 *)(g + 4)) = -0.027222225f * *((f32 *)(g + 0x40));
    *((f32 *)(g + 8)) = 0.0f;
    *((f32 *)(g + 0xC)) = 1.0f;
    for (i = 0; i < *((s16 *)(arg0 + 4)); i++) {
        u8 *row = *((u8 **)(g + 0x7C)) + i * 0x40;
        f = *((f32 *)(arg0 + i * 0x20 + 0xDC));
        *((f32 *)(row + 0x30)) = f;
        *((f32 *)(row + 0x34)) = f * f;
    }

    return obj;
}
