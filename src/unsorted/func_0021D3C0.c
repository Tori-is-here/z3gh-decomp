#include "m2c_prelude.h"
typedef struct Node Node;

extern u32 D_00428270, D_00428274;
extern Node *D_0042827C;
extern f32 D_00428280, D_00428284;
extern void set_render_runtime_float_pair_00231DF0(f32, f32);
extern void func_0021E130(Node *, u32);
extern void collect_and_render_records_for_node(Node *);

static inline s32 is_visible(void)
{
    u32 flags = D_00428274 & D_00428270;

    if ((flags & 0x80000000) && (flags & 2) == 2)
        return 1;
    return 0;
}

static inline void get(f32 *x, f32 *y)
{
    if (x)
        *x = D_00428280;
    if (y)
        *y = D_00428284;
}

void func_0021D3C0(void)
{
    f32 y, x;

    if (!is_visible())
        return;
    if (D_0042827C != 0) {
        get(&x, &y);
        set_render_runtime_float_pair_00231DF0(x, y);
        func_0021E130(D_0042827C, 0x18);
        collect_and_render_records_for_node(D_0042827C);
        set_render_runtime_float_pair_00231DF0(0.0f, 0.0f);
    }
}
