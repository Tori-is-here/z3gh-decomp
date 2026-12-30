#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Setup { f32 position[4]; s32 kind; u8 unknown_14[0x10]; u32 flags; s16 unknown_28; s16 resource; s16 texture; } Setup;
extern u8 *D_00427D24, *D_00427A54;
extern void *D_00571848[], *D_005718C8[];
extern void *create_ordered_resource_record_with_children(void *, u32, s32);
extern void func_0020C220(void *, void *, s32);
void func_002C5FB0(void **slot, Setup *setup)
{
    u8 *scene;
    void *record;

    if (!*(s32 *)(D_00427D24 + 0x1C8))
        return;
    scene = D_00427A54;
    record = *slot = create_ordered_resource_record_with_children(D_00571848[setup->resource], setup->flags, 0);
    if (!record)
        return;
    switch (setup->kind) {
    case 0:
        func_0020C220(record, *(void **)(scene + 0x20), 0);
        break;
    case 1:
        vu_copy(D_00427D24 + *(s32 *)(D_00427D24 + 0x1AC) * 16 + 0xE0, setup);
        break;
    case 3: {
        f32 origin[4];

        vu_clear(origin);
        func_0020C220(*slot, origin, 0);
        break;
    }
    default:
        func_0020C220(record, *(void **)(scene + 0x20), 0);
        break;
    }
    *(void **)(D_00427D24 + 0xD0) = D_00571848[0];
    *(s32 *)(D_00427D24 + 0xD8) = 0x3002000;
    if (setup->texture > 0)
        *(void **)(D_00427D24 + 0xD4) = D_005718C8[setup->texture];
}
