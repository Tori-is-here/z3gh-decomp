#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Scene {
    u8 unknown_00[0x10];
    void *node;
} Scene;
typedef struct Owner {
    u8 unknown_00[0x14];
    Scene *scene;
} Owner;
typedef struct Anchor {
    u8 unknown_00[0x30];
    f32 x;
    f32 y;
    f32 scale;
} Anchor;
typedef struct Panel {
    u8 unknown_00[8];
    s32 frame;
} Panel;
typedef struct Board {
    u8 unknown_000[0x30];
    Owner *owner;
    u8 unknown_034[0x10];
    Anchor *anchor;
    u8 unknown_048[0xF4];
    Panel panel;
} Board;
extern Board *D_00428554;
extern f32 D_0042803C;
extern s8 D_00584B92[];
extern void push_render_state_record(const void *);
extern void apply_render_position_vector(f32 *);
extern void build_and_dispatch_render_records_from_source_graph(void *, s32, f32);
extern void pop_render_state_record(void);

static inline f32 get_range(f32 end, f32 start)
{
    f32 range = end - start;

    return range;
}

static inline f32 get_height(void)
{
    f32 height = 50.0f + ((D_00584B92[0] + 1) * 100 + 136);

    return height;
}

static inline f32 get_half(f32 size)
{
    f32 half = size / 2.0f;

    return half;
}

void func_00309150(s32 is_second)
{
    Owner *owner = D_00428554->owner;
    f32 height = get_height();
    Anchor *anchor = D_00428554->anchor;
    f32 position[4];
    f32 offset[1];
    Panel *panel;
    f32 range;

    range = get_range(get_half(height) - 64.0f - 50.0f, 0.0f);
    offset[0] = range * (1.0f - anchor->scale / 100.0f);
    position[0] = anchor->x;
    position[1] = anchor->y;
    position[2] = 0.0f;
    position[0] = 0.0f;
    vu_negate(position, position);
    position[1] += offset[0];
    if (is_second)
        position[1] -= 100.0f;
    else if (position[1] > 0.0f)
        position[1] = 0.0f;
    panel = &D_00428554->panel;
    push_render_state_record(0);
    apply_render_position_vector(position);
    build_and_dispatch_render_records_from_source_graph(owner->scene->node, 1, panel->frame * D_0042803C);
    pop_render_state_record();
    panel->frame++;
}
