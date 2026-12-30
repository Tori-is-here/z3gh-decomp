#include "m2c_prelude.h"

extern void *memcpy_001256A0(void *, const void *, s32);
extern void *memset_00125858(void *, s32, s32);
extern u32 D_004284F0;
extern s32 D_004284F4;
extern f32 D_0044AAA0[16];
extern f32 D_0044AAE0[16];
extern u8 D_0044ABA0[0x100];
extern u8 D_005767F0[0x2000];
extern f32 D_005787F0[8];

static inline void fill_selected_effect_slots(void)
{
    s32 i;
    s32 offset;
    u8 *row;
    f32 *first;
    f32 *second;

    i = 0;
    offset = 0;
    row = D_0044ABA0;
    first = D_0044AAA0;
    second = D_0044AAE0;
    do {
        if ((D_004284F0 >> i) & 1u) {
            memcpy_001256A0(offset + (D_005767F0 + (D_004284F4 << 9)), D_005787F0, 0x20);
            memcpy_001256A0(row, D_005787F0, 0x10);
            *first = D_005787F0[6];
            *second = D_005787F0[7];
        }
        i++;
        offset += 0x20;
        row += 0x10;
        first++;
        second++;
    } while (i < 16);
}

void initialize_effect_template_records_for_mask(u32 mask)
{
    s32 block;
    D_005787F0[0] = 1.0f;
    D_004284F0 = mask;
    D_005787F0[1] = 1.0f;
    D_005787F0[2] = 1.0f;
    D_004284F4 = 0;
    D_005787F0[3] = 1.0f;
    memset_00125858(&D_005787F0[4], 0, 16);

    block = 0;
    do {
        D_004284F4 = block;
        fill_selected_effect_slots();
        block++;
    } while (block < 16);
    D_004284F4 = 0;
    fill_selected_effect_slots();
}
