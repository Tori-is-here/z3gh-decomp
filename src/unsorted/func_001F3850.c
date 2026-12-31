#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector4;

typedef struct Color {
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
} __attribute__((aligned(16))) Color;

typedef struct Work {
    u8 unknown_00[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 unknown_1C[8];
    f32 alpha;
    u8 *textures;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work work;
} Task;

extern f32 D_004280AC;
extern f32 D_004280B0;
extern f32 D_0042808C;
extern f32 D_00428090;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern s32 update_render_state_token_pair(s32, u32);
extern void queue_zbuf_register_update(u32, u32);
extern void set_resource_translation_context(u8 *, s32);
extern void set_render_dispatch_mode(s32);
extern void func_00137320(s32, s32, Color *, s32, u64, u64);
extern void save_vu_matrix_and_load_optional(void *);
extern void func_0013C380(f32);
extern void scale_vector4(f32, void *, void *);
extern void func_00137F50(void *, void *);
extern void flush_render_packet_batch(void);

static inline void add(void *a, void *b, void *out)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

static inline void subtract(void *b, void *a, void *out)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}

void func_001F3850(Task *task)
{
    Work *work = &task->work;
    if (work->z >= 0.0f) {
        Vector4 center = {D_004280AC / 2.0f, D_004280B0 / 2.0f, 0.0f, 1.0f};
        Vector4 coordinates[4] = {{0.0f, 0.0f, 0.0f, 1.0f},
                                  {1.0f, 0.0f, 0.0f, 1.0f},
                                  {0.0f, 1.0f, 0.0f, 1.0f},
                                  {1.0f, 1.0f, 0.0f, 1.0f}};
        s32 token;
        s32 state;
        Color colors[7] = {{0.7f, 0.8f, 1.0f, 1.0f}, {0.9f, 0.2f, 0.2f, 0.2f}, {0.2f, 0.7f, 1.0f, 0.2f},
                           {0.5f, 0.2f, 0.7f, 0.3f}, {1.0f, 0.1f, 0.0f, 0.2f}, {1.0f, 0.2f, 0.5f, 0.2f},
                           {1.0f, 0.6f, 0.1f, 0.2f}};
        f32 distances[7] = {0.0f, 0.3f, 0.7f, 0.9f, 1.1f, 1.3f, 1.8f};
        s32 i;
        f32 sizes[7] = {130.0f, 85.0f, 50.0f, 38.0f, 48.0f, 100.0f, 40.0f};
        Color *ring_colors = colors;
        Vector4 position;
        s32 j;
        Vector4 delta;
        f32 *ring_sizes = sizes;
        f32 *ring_distances = distances;
        vu_clear(&position);
        position.x = (work->x * D_004280AC) / D_0042808C;
        position.y = (work->y * D_004280B0) / D_00428090;
        subtract(&position, &center, &delta);
        token = 0x30000;
        state = update_render_state_token_pair(0, token);
        queue_zbuf_register_update(2, 1);
        g_mode_render_context_reset_word_00427EB8 = 0;
        set_resource_translation_context(work->textures, 0x2003000);
        set_render_dispatch_mode(1);
        for (i = 0; i < 7; i++) {
            Color color = ring_colors[i];
            f32 size = ring_sizes[i];
            color.alpha *= work->alpha;
            func_00137320(1, 0x926, &color, i ? 0x64 : 0x65, 0x48, 0);
            {
                Vector4 corners[4] = {{-size, -size, 0.0f, 1.0f},
                                      {size, -size, 0.0f, 1.0f},
                                      {-size, size, 0.0f, 1.0f},
                                      {size, size, 0.0f, 1.0f}};
                for (j = 0; j < 4; j++) {
                    Vector4 offset;
                    save_vu_matrix_and_load_optional(g_mode_vu_render_state_context_003A7000);
                    func_0013C380((work->x / (i + 1)) * 0.001f);
                    vu_transform_direction(&corners[j], &corners[j]);
                    vu_restore_transform();
                    scale_vector4(ring_distances[i], &offset, &delta);
                    add(&offset, &position, &offset);
                    vu_add(&corners[j], &corners[j], &offset);
                    func_00137F50(&corners[j], &coordinates[j]);
                }
            }
            flush_render_packet_batch();
        }

        set_render_dispatch_mode(0);
        queue_zbuf_register_update(2, 0);
        update_render_state_token_pair(0, state);
    }
}
