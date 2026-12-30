#include "m2c_prelude.h"

extern f32 D_003A7000[];
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void func_002A3660(void *, void *);
static inline void prefetch(void *p) { asm volatile { pref 0, 0(p) } }
#include "vu_inline.h"
void select_character_transform_matrix_with_vu_save(u8 *node_, s32 index, void *out_)
{
    u8 *entry;
    u8 *next;
    u8 *node;
    void *out;
    node = node_;
    entry = *(u8 **)(*(u8 **)(node_ + 4) + 0x14) + index * 0x50;
    out = out_;
    if (out != 0)
        push_vu_register_state(D_003A7000);
    prefetch(next);
    func_002A3660(node, entry);
    if (out != 0) {
        vu_store_transform(out);
        pop_vu_register_states(1);
    }
}
