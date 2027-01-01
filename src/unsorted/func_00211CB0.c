#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Setup {
    s32 slot;
    u8 unknown_04[8];
    s32 flags;
    u8 unknown_10[0x14];
    f32 delay;
    u8 unknown_28[4];
    f32 speed;
    u8 unknown_30[0x18];
    f32 size;
} Setup;

typedef struct Task {
    u8 unknown_00[0x14];
    f32 time;
    f32 limit;
    s16 side;
    Setup setup;
} Task;

typedef struct Slot {
    f32 position[4];
    u8 unknown_10[0x10];
    f32 direction[4];
    u8 unknown_30[0x10];
    f32 color[3];
    u8 unknown_4C[4];
    f32 matrix[4][4];
    f32 alpha;
    u8 unknown_94[0x20];
    f32 first_alpha, middle_alpha, last_alpha;
} Slot;

typedef struct Render {
    u8 unknown_0000[0x892C];
    s32 is_halted;
    f32 step;
    u8 unknown_8934[0x28];
    f32 hold;
    u8 unknown_8960[0x192];
    s8 is_timed;
    s8 side;
} Render;

typedef struct Effects {
    u8 unknown_00[0x70];
    u32 texture_tag;
} Effects;

extern Slot D_0053FB50[];
extern Effects *D_004279D0;
extern u32 D_00427918;
extern Render *g_render_data_base;
extern f32 D_0042808C, D_00428090;
extern f32 D_004346D0[], D_004346FC[], D_00412610[];
extern void func_0020FAA0(void);
extern void func_0020D970(Task *);
extern void func_0020D7D0(void *, f32 *, Task *);
extern int enqueue_dma_transfer(u32, u32, u32, u32, u32, u64, u32, u32);
extern void prepare_dual_context_records(s32);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void transform_vectors_with_vu_matrix(void *);
extern void queue_zbuf_register_update(u32, u32);
extern s32 update_render_state_token_pair(s32, u32);
extern void func_00135140(s32, s32, f32 *, s32, s64, s32);
extern void func_001369C0(const void *, const void *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void emit_render_packet_state(s32);
extern void flush_render_packet_batch(void);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, const void *);

/* Start value of the texture coordinate: {0, 0, 1, 1}. */
extern const f32 D_00404840[];

static inline void load_vector(f32 *to, const f32 *from)
{
    f32 x = from[0];
    f32 y = from[1];
    f32 z = from[2];
    f32 w = from[3];

    to[0] = x;
    to[1] = y;
    to[2] = z;
    to[3] = w;
}

static inline void store_vector(const void *from, void *to)
{
    asm volatile {
        lqc2 vf1, 0(from)
        sqc2 vf1, 0(to)
    }
}

/* Turns a point with the current VU0 matrix. */
static inline void transform_point(const void *point, void *result)
{
    asm volatile {
        lqc2 vf1, 0(point)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
        sqc2 vf1, 0(result)
    }
}

static inline s32 is_halted(Render *render)
{
    s32 halted;

    if (render)
        halted = render->is_halted;
    else
        halted = 0;
    return halted;
}

static inline s32 is_frozen(Render *render)
{
    s32 frozen;

    if (render)
        frozen = render->is_timed != 0 && render->hold > 0.0f;
    else
        frozen = 0;
    return frozen;
}

static inline s32 frozen_side(Render *render)
{
    s32 side;

    if (render)
        side = render->is_timed != 0 && render->hold > 0.0f ? render->side : -1;
    else
        side = -1;
    return side;
}

static inline s32 is_side_frozen(Render *render, s32 side)
{
    if (is_frozen(render) && side == frozen_side(render))
        return 1;
    return 0;
}

static inline f32 divide(f32 a, f32 b)
{
    return a / b;
}

/* Finds the texture coordinate of the place where a point appears on the screen. */
static inline void project(f32 *coordinate, f32 *point, f32 *world)
{
    f32 screen[4];
    f32 x;
    f32 y;
    f32 depth;
    f32 inverse;

    transform_point(point, world);
    save_vu_matrix_and_load_optional(D_00412610);
    transform_point(world, screen);
    vu_restore_transform();
    depth = screen[2];
    if (0.0f != depth)
        depth = D_004346FC[0] / depth;
    x = 0.5f * D_0042808C + depth * (screen[0] * D_004346D0[0]);
    y = 0.5f * D_00428090 + depth * (screen[1] * D_004346D0[1]);
    /* Nothing reads the inverse, but working it out changes where the compiler keeps 1.0f. */
    inverse = 1.0f;
    if (depth != 0.0f)
        inverse = 1.0f / depth;
    coordinate[0] = 0.003f + x / D_0042808C;
    coordinate[1] = 0.003f + y / D_00428090;
}

/* Draws one frame of a shock wave: a grid of 8 by 8 cells that shows the picture behind it
 * through points pushed out of place. Then it fades and moves the wave. */
void func_00211CB0(Task *task)
{
    Setup *setup = &task->setup;
    Slot *slot = &D_0053FB50[setup->slot];
    f32 position[4];
    f32 origin[4];
    f32 world[4];
    f32 coordinate[4];
    f32 points[8][4];
    f32 coordinates[8][4];
    f32 color[4];
    f32 offset[4];

    if ((setup->flags & 2) && task->time >= setup->delay) {
        setup->flags &= ~2;
        task->limit -= setup->delay;
    }
    if (D_004279D0->texture_tag == 0)
        return;
    func_0020FAA0();
    enqueue_dma_transfer(0, 1, 1, 0, 0, (u64)D_004279D0->texture_tag & 0xFFFFFFF, 6, 0);
    if (!(setup->flags & 2)) {
        s32 i;
        s32 count = 0;
        u32 state;
        f32 step;
        Render *render;
        f32 half;
        s32 j;

        load_vector(coordinate, D_00404840);
        step = divide(setup->size, 7.0f);
        state = D_00427918;
        color[0] = slot->color[0];
        color[1] = slot->color[1];
        color[2] = slot->color[2];
        color[3] = slot->alpha;
        func_0020D970(task);
        push_vu_register_state(0);
        transform_vectors_with_vu_matrix(slot->matrix);
        queue_zbuf_register_update(2, 1);
        if (setup->flags & 8)
            update_render_state_token_pair(2, (D_00427918 & 0xFFF9FFFF) | 0x20000);
        func_00135140(1, 0x924, color, -1, 0x44, 5);
        vu_clear(position);
        vu_clear(origin);
        half = 7.0f * step / 2.0f;
        position[0] = -half;
        position[1] = half;
        position[2] = 0.0f;
        position[3] = 1.0f;
        for (i = 0; i <= 7; i++) {
            for (j = 0; j <= 7; j++) {
                if (i == 0) {
                    func_0020D7D0(origin, position, task);
                    project(coordinate, position, world);
                    func_001369C0(position, coordinate);
                    position[1] -= step;
                    func_0020D7D0(origin, position, task);
                    project(coordinate, position, world);
                    func_001369C0(position, coordinate);
                    store_vector(position, points[j]);
                    store_vector(coordinate, coordinates[j]);
                    position[0] += step;
                    position[1] += step;
                } else {
                    func_001369C0(points[j], coordinates[j]);
                    vu_copy(position, points[j]);
                    position[1] -= step;
                    func_0020D7D0(origin, position, task);
                    project(coordinate, position, world);
                    func_001369C0(position, coordinate);
                    store_vector(position, points[j]);
                    store_vector(coordinate, coordinates[j]);
                }
            }
            if (count != 7) {
                emit_render_packet_state(1);
                count++;
            } else {
                flush_render_packet_batch();
            }
        }
        pop_vu_register_states(1);
        queue_zbuf_register_update(2, 0);
        update_render_state_token_pair(2, state);
        render = g_render_data_base;
        if (!is_halted(render) && !is_side_frozen(render, task->side)) {
            f32 fraction = task->time / task->limit;
            f32 *direction;
            f32 *matrix;

            if (fraction <= 0.5f)
                slot->alpha =
                    slot->first_alpha * (1.0f - 2.0f * fraction) + 2.0f * (slot->middle_alpha * fraction);
            else
                slot->alpha = slot->middle_alpha * (2.0f * (1.0f - fraction)) +
                              slot->last_alpha * (2.0f * fraction - 1.0f);
            direction = slot->direction;
            scale_normalize_xyz_copy_and_return_length(setup->speed, offset, direction);
            vu_add(slot->position, slot->position, offset);
            matrix = D_0053FB50[setup->slot].matrix[0];
            save_vu_matrix_and_load_optional(matrix);
            vu_load_position(slot->position);
            vu_store_transform(matrix);
            vu_restore_transform();
        }
    }
    prepare_dual_context_records(0);
}
