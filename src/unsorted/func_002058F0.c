#include "m2c_prelude.h"
#include "vu_matrix_state.h"
#include "vu_inline.h"

typedef union Vector {
    u128 align;
    f32 value[4];
} Vector;

typedef struct Config {
    u8 unknown_00[8];
    u32 flags;
    u8 unknown_0C[0x24];
    u8 unknown_30[0x2C];
    u32 texture;
    u8 unknown_60[0x50];
    s32 blend;
} Config;

typedef struct Node {
    struct Node *next;
    u8 unknown_04[8];
    u32 hidden;
    Vector position;
    u8 unknown_20[0x10];
    Vector rotation;
    u8 unknown_40[0x10];
    Vector scale;
    Vector color;
    f32 offset_x;
    f32 offset_y;
} Node;

typedef struct Emitter {
    u8 unknown_00[0x14];
    Config *config;
    u8 unknown_18[0x24];
    Node *first;
    u8 unknown_40[4];
    u8 list_end[4];
} Emitter;

typedef struct Descriptor {
    u8 unknown_00[8];
    u32 texture;
} Descriptor;

extern u64 D_00404620[];
extern u32 D_00427918;
extern Descriptor *g_descriptor_context_pointer_00428238;
extern Vector *D_0042823C;
extern f32 D_0044AAB8[];
extern f32 D_0044AAF8[];
extern u64 update_render_value_pair_a(u32, u64);
extern void update_render_state_words(u32, u32, u32, u32, u32);
extern void queue_zbuf_register_update(u32, u32);
extern void update_render_state_token_pair(u32, u32);
extern void apply_quaternion_transform_to_vu_matrix(const void *, const void *);
extern void set_global_float_quad(f32, f32, f32, f32);
extern void process_transform_matrix_descriptor(void *);

static inline void scale_matrix(Vector *scale)
{
    asm volatile {
        lqc2 vf1,0(scale)
        vmulx.xyz vf28,vf28,vf1x
        vmuly.xyz vf29,vf29,vf1y
        vmulz.xyz vf30,vf30,vf1z
    }
}

static inline void draw_node(Node *node, Config *config)
{
    Vector scaled;
    f32 *color;
    if (node->hidden & 1)
        return;
    apply_quaternion_transform_to_vu_matrix(&node->rotation, &node->position);
    scale_matrix(&node->scale);
    if (D_0042823C != 0) {
        vu_multiply(&scaled, &node->color, D_0042823C);
        color = scaled.value;
    } else {
        color = node->color.value;
    }
    set_global_float_quad(color[0], color[1], color[2], color[3]);
    D_0044AAB8[0] = node->offset_x;
    D_0044AAF8[0] = node->offset_y;
    g_descriptor_context_pointer_00428238->texture = config->texture;
    process_transform_matrix_descriptor(g_descriptor_context_pointer_00428238);
    copy_vu_matrix_stack_top_or_load(0);
}

/* Draws all models of an emitter, each with its own place, scale, color and texture offset. */
void func_002058F0(Emitter *emitter)
{
    Config *config = emitter->config;
    Node *node = emitter->first;
    Node *end = (Node *)emitter->list_end;
    u32 mask = 0;
    u32 previous = D_00427918;
    if (config->flags & 1) {
        mask |= 0x20000800;
        update_render_value_pair_a(0, D_00404620[config->blend]);
    }
    if (config->flags & 2)
        mask |= 0x1000;
    if (mask != 0)
        update_render_state_words(mask, 0, 0, mask, 0);
    queue_zbuf_register_update(0, config->flags & 0x02000000 ? 1 : 0);
    if (!(config->flags & 0x01000000))
        update_render_state_token_pair(0, (D_00427918 & 0xFFF9FFFF) | 0x20000);
    push_vu_register_state(0);
    update_render_state_words(0x80000000, 0, 0, 0, 0);
    update_render_state_words(0x700, 0, 0, 0x300, 0);
    while (node != end) {
        draw_node(node, config);
        node = node->next;
    }
    set_global_float_quad(1.0f, 1.0f, 1.0f, 1.0f);
    update_render_state_words(0, 0x80000000, 0, 0, 0);
    update_render_state_words(0, 0x700, 0, 0, 0);
    discard_vu_matrix_states(1);
    D_0044AAB8[0] = 0.0f;
    D_0044AAF8[0] = 0.0f;
    update_render_state_token_pair(0, previous);
    if (mask != 0)
        update_render_state_words(0, mask, 0, 0, 0);
}
