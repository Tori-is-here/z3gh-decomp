#include "m2c_prelude.h"

extern f32 D_003A7000[];
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void apply_character_quaternion_transform_hierarchy(void *);
static inline void prefetch(void *p) { asm volatile { pref 0, 0(p) } }
static inline void store_transform(void *dst)
{
    asm volatile {
        .set noreorder
        sqc2 vf28, 0(dst)
        sqc2 vf29, 0x10(dst)
        sqc2 vf30, 0x20(dst)
        sqc2 vf31, 0x30(dst)
        .set reorder
    }
}
void func_002A3AF0(void *node, void *out)
{
    u8 *next;
    if (out != 0)
        push_vu_register_state(D_003A7000);
    prefetch(next);
    apply_character_quaternion_transform_hierarchy(node);
    if (out != 0) {
        store_transform(out);
        pop_vu_register_states(1);
    }
}
