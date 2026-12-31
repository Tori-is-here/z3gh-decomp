#include "m2c_prelude.h"
typedef struct Node Node;

extern u8 *g_render_data_base;
extern u8 D_00541CE0[];
extern f32 D_00428280, D_00428284;
extern void set_render_runtime_float_pair_00231DF0(f32, f32);
extern void func_00241550(void);
extern void collect_and_render_records_for_node(Node *);

static inline void get(f32 *x, f32 *y)
{
    if (x)
        *x = D_00428280;
    if (y)
        *y = D_00428284;
}

void func_00243BE0(void)
{
    f32 y, x;

    s32 i;

    get(&x, &y);
    set_render_runtime_float_pair_00231DF0(x, y);
    func_00241550();
    set_render_runtime_float_pair_00231DF0(0.0f, 0.0f);
    for (i = 0; i < *(s32 *)(g_render_data_base + 0x8918); i++) {
        if (*(s16 *)(g_render_data_base + 0x8984) == 0) {
            Node *node = *(Node **)(D_00541CE0 + i * 0x64 + 0x26C);
            if (node != 0)
                collect_and_render_records_for_node(node);
        }
    }
}
