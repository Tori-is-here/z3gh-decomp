#include "m2c_prelude.h"
#include "vu_inline.h"
extern void (*D_0041F7E0[])(void);
extern u8 * D_00428160;
void func_001A9D10(void)
{
    s32 i;
    u8 *base;
    u8 *out;
    u8 *entry;
    u8 *src;
    u8 *dst;
    s32 state;
    i = 0;
    base = D_00428160;
    out = base + 0xA0;
    while (i < *((s32 *)(D_00428160 + 0x8918))) {
        entry = base + i * 0x2030U + 0x830;
        if (*((s8 *)(entry + 0x2005)) == 0) {
            src = entry + 0xA0;
            dst = out + i * 16U;
            vu_copy(dst, src);
            src = entry + 0xB0;
            dst = out + i * 16U + 0x40;
            vu_copy(dst, src);
        }
        i++;
    }

    state = *((s32 *)(out + 0x184));
    if (state >= 0 && state < 5) {
        D_0041F7E0[state]();
    }
    if (*((s32 *)(base + 0x892C)) == 0) {
        *((f32 *)(out + 0x138)) =
            *((f32 *)(out + 0x138)) + *((f32 *)(out + 0x130)) * *((f32 *)(base + 0x8930));
    }
}
