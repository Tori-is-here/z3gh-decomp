#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Particle Particle;

struct Particle {
    Particle *next;
    Particle *previous;
    f32 age;
    u32 flags;
    Vector4 position;
    u8 unknown_20[0x10];
    Vector4 color;
};

typedef struct Descriptor {
    u8 unknown_00[0x44];
    f32 width;
    f32 height;
    s32 texture;
    f32 spacing;
    f32 radius;
    s32 extent;
    s32 range;
    void *bounds;
    void *matrix;
} Descriptor;

typedef struct Record {
    u8 unknown_00[0x14];
    Descriptor *descriptor;
    u8 unknown_18[0x24];
    Particle *first;
    u8 unknown_40[4];
    Particle *end;
} Record;

extern Vector4 *D_0042823C;
extern s32 D_00427F00;
extern void *D_00427F04;
extern void *allocate_16byte_aligned_block(s32);
extern void save_vu_matrix_and_load_optional(void *);
extern s32 invert_affine_matrix_or_current_vu_transform(void *);
extern void push_vu_register_state(const void *);
extern void copy_vu_matrix_stack_top_or_load(const void *);
extern void pop_vu_register_states(s32);
extern s32 is_transform_position_rejected_by_bounds(void *, Vector4 *, f32);
extern void queue_zbuf_register_update(s32, s32);
extern void flush_render_packet_batch(void);
extern void emit_render_packet_state(s32);
extern void func_00135140(s32, u32, void *, s32, u64, s32);
extern void func_001369C0(const void *, const void *);
extern void copy_render_resource_units(void *, void *, s32);
extern s32 enqueue_dma_transfer(u32, u32, u32, u32, u64, u32, u32, u32);

static inline f32 absolute(f32 value)
{
    asm volatile {
        abs.s value, value
    }
    return value;
}

static inline s32 get_cell(f32 *place, f32 spacing)
{
    s32 cell = 0.5f + absolute(*place) / spacing;
    if (*place < 0.0f)
        return -cell;
    return cell;
}

static inline void vu_swap_transforms(void)
{
    asm volatile {
        vmove.xyzw vf1, vf28
        vmove.xyzw vf2, vf29
        vmove.xyzw vf3, vf30
        vmove.xyzw vf4, vf31
        vmove.xyzw vf28, vf24
        vmove.xyzw vf29, vf25
        vmove.xyzw vf30, vf26
        vmove.xyzw vf31, vf27
        vmove.xyzw vf24, vf1
        vmove.xyzw vf25, vf2
        vmove.xyzw vf26, vf3
        vmove.xyzw vf27, vf4
    }
}

static inline void set_vector(Vector4 *vector, f32 x, f32 y, f32 z, f32 w)
{
    vector->v[0] = x;
    vector->v[1] = y;
    vector->v[2] = z;
    vector->v[3] = w;
}

static inline void vu_load_sum(Vector4 *a, Vector4 *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
    }
}

static inline void vu_load_difference(Vector4 *a, Vector4 *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
    }
}

static inline void vu_store_sum(Vector4 *dst, Vector4 *a)
{
    asm volatile {
        lqc2 vf2, 0(a)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

static inline void vu_store_difference(Vector4 *dst, Vector4 *a)
{
    asm volatile {
        lqc2 vf2, 0(a)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}

/* Draws a grid of repeated particles, only those cells that the camera can see. */
void func_002033F0(Record *record)
{
    Descriptor *descriptor = record->descriptor;
    Particle *particle = record->first;
    Particle *end = (Particle *)&record->end;
    Vector4 *points;
    Vector4 place;
    Vector4 grid;
    Vector4 origin;
    Vector4 corners[4];
    Vector4 coordinates[4];
    Vector4 tinted;
    Vector4 right;
    Vector4 up;
    Vector4 *color;
    s32 count;
    s32 size;
    s32 column, row, layer;
    s32 i, j, k;
    f32 spacing, half, near, far;
    if (particle == end)
        return;
    count = 0;
    points = allocate_16byte_aligned_block(0x1000);
    spacing = descriptor->spacing;
    half = 0.5f * spacing;
    size = descriptor->extent * 2 + 1;
    near = -1.73f * half;
    far = spacing * descriptor->range;
    save_vu_matrix_and_load_optional(descriptor->matrix);
    invert_affine_matrix_or_current_vu_transform(NULL);
    vu_store_position(&origin);
    vu_restore_transform();
    column = get_cell(&origin.v[0], spacing) - descriptor->extent;
    row = get_cell(&origin.v[1], spacing) - descriptor->extent;
    layer = get_cell(&origin.v[2], spacing) - descriptor->extent;
    grid.v[0] = 0.0f;
    grid.v[1] = row * spacing;
    grid.v[2] = 0.0f;
    grid.v[3] = 1.0f;
    push_vu_register_state(NULL);
    save_vu_matrix_and_load_optional(descriptor->matrix);
    vu_swap_transforms();
    for (i = 0; i < size; i++) {
        if (grid.v[1] < -half) {
            grid.v[1] += spacing;
            continue;
        }
        grid.v[0] = column * spacing;
        for (j = 0; j < size; j++) {
            grid.v[2] = layer * spacing;
            for (k = 0; k < size; k++) {
                vu_swap_transforms();
                vu_transform_point(&place, &grid);
                vu_swap_transforms();
                if (near < place.v[2] && place.v[2] < far &&
                    !is_transform_position_rejected_by_bounds(descriptor->bounds, &place,
                                                              descriptor->radius)) {
                    points[count].v[0] = grid.v[0];
                    points[count].v[1] = grid.v[1];
                    points[count].v[2] = grid.v[2];
                    points[count].v[3] = grid.v[3];
                    count++;
                    if (count >= 0x100)
                        goto done;
                }
                grid.v[2] += spacing;
            }
            grid.v[0] += spacing;
        }
        grid.v[1] += spacing;
    }
done:
    queue_zbuf_register_update(0, 1);
    {
        u64 blend = 0x44;
        u32 mode = 0x100924;
        s32 texture = descriptor->texture;
        vu_translate(&points[0]);
        if (D_0042823C) {
            vu_multiply(&tinted, &particle->color, D_0042823C);
            color = &tinted;
        } else {
            color = &particle->color;
        }
        func_00135140(1, mode, color, texture, blend, 5);
    }
    for (; particle != end; particle = particle->next) {
        {
            Vector4 *corner = &corners[0];
            set_vector(&right, descriptor->width, 0.0f, 0.0f, 1.0f);
            set_vector(&up, 0.0f, descriptor->height, 0.0f, 1.0f);
            vu_load_difference(&particle->position, &right);
            vu_store_sum(corner, &up);
            vu_load_sum(&particle->position, &right);
            vu_store_sum(&corners[1], &up);
            vu_load_difference(&particle->position, &right);
            vu_store_difference(&corners[2], &up);
            vu_load_sum(&particle->position, &right);
            vu_store_difference(&corners[3], &up);
            set_vector(&coordinates[0], 0.0f, 0.0f, 1.0f, 1.0f);
            set_vector(&coordinates[1], 1.0f, 0.0f, 1.0f, 1.0f);
            set_vector(&coordinates[2], 0.0f, 1.0f, 1.0f, 1.0f);
            set_vector(&coordinates[3], 1.0f, 1.0f, 1.0f, 1.0f);
            func_001369C0(corner, &coordinates[0]);
            func_001369C0(&corners[1], &coordinates[1]);
            func_001369C0(&corners[2], &coordinates[2]);
            func_001369C0(&corners[3], &coordinates[3]);
        }
        if (particle->next != end)
            emit_render_packet_state(-1);
    }
    flush_render_packet_batch();
    copy_vu_matrix_stack_top_or_load(NULL);
    if (count > 1) {
        u8 *packets = allocate_16byte_aligned_block(0x20010);
        u8 *packet = packets;
        for (i = 1; i < count; i++) {
            u8 *body;
            u8 *tail;
            vu_translate(&points[i]);
            copy_render_resource_units(packet, D_00427F04, 0x1F);
            body = packet + 0x10;
            vu_store_transform(body + 0x10);
            tail = body + 0x1E0;
            ((u32 *)tail)[0] = 0x50000000;
            ((u32 *)tail)[1] = D_00427F00 & 0x0FFFFFFF;
            ((u32 *)tail)[2] = 0;
            ((u32 *)tail)[3] = 0;
            packet = tail + 0x10;
            copy_vu_matrix_stack_top_or_load(NULL);
        }
        ((u32 *)packet)[0] = 0x70000000;
        ((u32 *)packet)[1] = 0;
        ((u32 *)packet)[2] = 0;
        ((u32 *)packet)[3] = 0;
        enqueue_dma_transfer(0, 1, 1, 1, (u32)packets & 0x0FFFFFFF, 0, 0, 0);
    }
    pop_vu_register_states(1);
}
