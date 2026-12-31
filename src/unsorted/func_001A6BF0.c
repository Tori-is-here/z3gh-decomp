#include "m2c_prelude.h"
#include "depth_render_record.h"

extern void *allocate_16byte_aligned_block_from_end(u32);
extern void *memcpy(void *, const void *, u32);

typedef struct {
    f32 v[4];
} Vector;

extern f32 D_0044AAA0[16], D_0044AAE0[16];
extern Vector D_0044ABA0[16];

void func_001A6BF0(DepthRenderRecord *record)
{
    const u32 *header = (const u32 *)record->resource_item_address_0c;
    f32 *callback_data = (f32 *)record->callback_data_260;
    f32 *block;
    s32 mode;
    if (header != 0) {
        mode = (s32)(*header & 0x03C00000u) >> 22;
        if (mode == 0)
            return;
        switch (mode) {
        case 6:
            callback_data[0] = D_0044AAA0[6];
            callback_data[1] = D_0044AAE0[6];
            break;

        case 7:
            callback_data[0] = D_0044AAA0[7];
            callback_data[1] = D_0044AAE0[7];
            break;

        case 8:
            callback_data[0] = D_0044AAA0[8];
            callback_data[1] = D_0044AAE0[8];
            break;

        case 9:
            callback_data[0] = D_0044AAA0[9];
            callback_data[1] = D_0044AAE0[9];
            break;

        case 10:
            block = allocate_16byte_aligned_block_from_end(0x20u);
            memcpy(block, &D_0044ABA0[10], 0x10u);
            block[4] = D_0044AAA0[10];
            block[5] = D_0044AAE0[10];
            record->callback_data_260[0] = (u32)block;
            break;

        case 11:
            block = allocate_16byte_aligned_block_from_end(0x20u);
            memcpy(block, &D_0044ABA0[11], 0x10u);
            block[4] = D_0044AAA0[11];
            block[5] = D_0044AAE0[11];
            record->callback_data_260[0] = (u32)block;
            break;

        case 12:
            block = allocate_16byte_aligned_block_from_end(0x20u);
            memcpy(block, &D_0044ABA0[12], 0x10u);
            block[4] = D_0044AAA0[12];
            block[5] = D_0044AAE0[12];
            record->callback_data_260[0] = (u32)block;
            break;

        case 13:
            block = allocate_16byte_aligned_block_from_end(0x20u);
            memcpy(block, &D_0044ABA0[13], 0x10u);
            block[4] = D_0044AAA0[13];
            block[5] = D_0044AAE0[13];
            record->callback_data_260[0] = (u32)block;
            break;
        }
    }
}
