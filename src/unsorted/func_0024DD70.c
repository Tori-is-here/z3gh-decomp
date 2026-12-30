#include "m2c_prelude.h"
#include "vu_inline.h"
extern u8 *g_render_data_base;
extern u32 advance_pseudorandom_state(s32);
extern void func_001E46B0(void *, void *);
extern void func_0024D450(void *, void *, u8 *, u8 *);
extern void func_0024D6B0(void *, void *, u8 *, s32, f32);
static inline s32 battle_event(void)
{
    if (!g_render_data_base)
        return 0;
    return *(s16 *)(g_render_data_base + 0x8984);
}
static inline f32 random_unit(void)
{
    return (f32)(advance_pseudorandom_state(8) & 0xFF) / 255.0f;
}
static inline void vu_difference(void *a, void *b, void *difference)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(difference)
    }
}
void func_0024DD70(void *rotation, void *origin, u8 *character, u8 *setup, f32 limit)
{
    f32 difference[4];
    f32 target[4];

    if (battle_event()) {
        func_0024D450(rotation, origin, character, setup);
        return;
    }
    if (*(s16 *)(setup + 0xE0) == 1) {
        vu_copy(target, origin);
        func_001E46B0(*(void **)(character + 0x1354), target);
        target[1] += 5.0f * (0.5f - random_unit());
        vu_difference(target, origin, difference);
    } else {
        vu_copy(target, origin);
        func_001E46B0(*(void **)(character + 0x1354), target);
        vu_difference(target, origin, difference);
    }
    func_0024D6B0(rotation, difference, character, *(s16 *)(setup + 0x10), limit);
}
