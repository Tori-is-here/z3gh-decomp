#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Effect {
    s32 slot;
    u8 unknown_04[8];
    s32 flags;
    u8 unknown_10[4];
    s32 segments;
    u8 unknown_18[0xC];
    f32 delay;
    f32 radius;
    f32 speed;
    f32 growth;
    f32 widths[3];
    f32 offsets[2];
} Effect;

typedef struct Task {
    u8 unknown_00[0x14];
    f32 time;
    f32 duration;
    s16 side;
    u8 unknown_1E[2];
    Effect effect;
} Task;

typedef struct Slot {
    f32 position[4];
    u8 unknown_10[0x10];
    f32 direction[4];
    u8 unknown_30[0x10];
    f32 color[3];
    u8 unknown_4C[4];
    f32 matrix[16];
    f32 alpha, first_radius, last_radius;
    u8 unknown_9C[0x10];
    f32 first_offset, second_offset, first_alpha, middle_alpha, last_alpha;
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
extern Render *g_render_data_base;
extern u32 D_00427918;
extern s8 D_00428074;
extern f32 D_0042808C, D_00428090;
extern f32 D_004346D0[], D_004346D4[], D_004346FC[];
extern f32 D_00412610[];
extern void func_0020D970(Task *);
extern void func_00135140(s32, u32, const void *, s32, u64, s32);
extern void func_001369C0(const void *, const void *);
extern void *allocate_16byte_aligned_block(s32);
extern void enqueue_dma_transfer(u32, u32, u32, u32, u64, u32, u32, u32);
extern void queue_zbuf_register_update(u32, u32);
extern void update_render_state_token_pair(s32, u32);
extern void push_vu_register_state(s32);
extern void pop_vu_register_states(s32);
extern void transform_vectors_with_vu_matrix(f32 *);
extern void save_vu_matrix_and_load_optional(const void *);
extern void lookup_phase_sine_cosine(s32, f32 *, f32 *);
extern void flush_render_packet_batch(void);
extern void set_render_dispatch_mode(s32);
extern void emit_render_packet_state(s32);
extern void prepare_dual_context_records(s32);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, f32 *, const f32 *);

/* Start values of the six vectors below: {0, 0, 0, 1} twice, then {0, 0, 1, 1}. */
extern const f32 D_004047E0[], D_004047F0[], D_00404800[], D_00404810[], D_00404820[], D_00404830[];

static inline void copy_vector(f32 *to, const f32 *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
    to[3] = from[3];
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

/* Degrees to the game's angle units, where 0x8000 is half a turn. */
static inline s16 get_phase(f32 degrees)
{
    return (s32)(32768.0f * degrees / 180.0f);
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

static inline f32 frame_step(void)
{
    if (g_render_data_base != 0)
        return g_render_data_base->step;
    return (D_00428074 != 3) ? 1.0f : 1.2f;
}

/* Draws one frame of a shock disc: three bands from the middle outwards that show the
 * picture behind them slightly shifted. Then it widens the bands, and fades and moves them. */
void func_00212580(Task *task)
{
    Effect *effect = &task->effect;
    Slot *slot = &D_0053FB50[effect->slot];

    if ((effect->flags & 2) && task->time >= effect->delay) {
        effect->flags &= ~2;
        task->duration -= effect->delay;
    }
    if (!D_004279D0->texture_tag)
        return;
    enqueue_dma_transfer(0, 1, 1, 0, 0, D_004279D0->texture_tag & 0x0FFFFFFF, 6, 0);
    if (!(effect->flags & 2)) {
        f32 first[4];
        f32 second[4];
        f32 first_world[4];
        f32 second_world[4];
        f32 first_uv[4];
        f32 second_uv[4];
        f32 color[4];
        Render *render;
        f32 radii[4];
        f32 offsets[4];
        f32 movement[4];
        f32 first_projected[4];
        f32 second_projected[4];
        u32 state;
        s32 i;
        f32 *sines;
        s32 pass;
        s32 phase;
        f32 *cosines;
        s32 step;

        copy_vector(first, D_004047E0);
        copy_vector(second, D_004047F0);
        copy_vector(first_world, D_00404800);
        copy_vector(second_world, D_00404810);
        copy_vector(first_uv, D_00404820);
        copy_vector(second_uv, D_00404830);
        state = D_00427918;
        color[0] = slot->color[0];
        color[1] = slot->color[1];
        color[2] = slot->color[2];
        color[3] = slot->alpha;
        func_0020D970(task);
        push_vu_register_state(0);
        transform_vectors_with_vu_matrix(slot->matrix);
        queue_zbuf_register_update(2, 1);
        if (effect->flags & 8)
            update_render_state_token_pair(2, (D_00427918 & 0xFFF9FFFF) | 0x20000);
        sines = allocate_16byte_aligned_block((effect->segments + 1) * 8);
        phase = 0;
        step = get_phase(360.0f / effect->segments);
        cosines = sines + effect->segments + 1;
        for (i = 0; i < effect->segments; i++) {
            lookup_phase_sine_cosine(phase, &sines[i], &cosines[i]);
            phase += step;
        }
        sines[i] = sines[0];
        cosines[i] = cosines[0];
        radii[0] = 0.01f;
        radii[1] = radii[0] + effect->widths[0];
        radii[2] = radii[1] + effect->widths[1];
        radii[3] = radii[2] + effect->widths[2];
        offsets[0] = 0.0f;
        offsets[1] = effect->offsets[0];
        offsets[2] = effect->offsets[1];
        offsets[3] = 0.0f;
        set_render_dispatch_mode(1);
        for (pass = 0; pass < 3; pass++) {
            if (pass != 0)
                emit_render_packet_state(1);
            else
                func_00135140(1, 0x924, color, -1, 0x44, 5);
            for (i = 0; i < effect->segments + 1; i++) {
                f32 sine = sines[i];
                f32 cosine = cosines[i];
                f32 first_x, first_y;
                f32 second_z;
                f32 first_z;
                f32 second_x, second_y;

                first[0] = sine * radii[pass];
                second[0] = sine * radii[pass + 1];
                first[1] = cosine * radii[pass];
                second[1] = cosine * radii[pass + 1];
                transform_point(first, first_world);
                transform_point(second, second_world);
                save_vu_matrix_and_load_optional(D_00412610);
                transform_point(first_world, first_projected);
                vu_restore_transform();
                first_z = first_projected[2];
                if (first_z != 0.0f)
                    first_z = D_004346FC[0] / first_z;
                first_x = first_z * (first_projected[0] * D_004346D0[0]) + 0.5f * D_0042808C;
                first_y = first_z * (first_projected[1] * D_004346D4[0]) + 0.5f * D_00428090;
                save_vu_matrix_and_load_optional(D_00412610);
                transform_point(second_world, second_projected);
                vu_restore_transform();
                second_z = second_projected[2];
                if (second_z != 0.0f)
                    second_z = D_004346FC[0] / second_z;
                second_x = second_z * (second_projected[0] * D_004346D0[0]) + 0.5f * D_0042808C;
                second_y = second_z * (second_projected[1] * D_004346D4[0]) + 0.5f * D_00428090;
                first_uv[0] = 0.003f + (first_x + sine * offsets[pass]) / D_0042808C;
                first_uv[1] = 0.003f + (first_y + cosine * offsets[pass]) / D_00428090;
                second_uv[0] = 0.003f + (second_x + sine * offsets[pass + 1]) / D_0042808C;
                second_uv[1] = 0.003f + (second_y + cosine * offsets[pass + 1]) / D_00428090;
                func_001369C0(first, first_uv);
                func_001369C0(second, second_uv);
            }
        }
        flush_render_packet_batch();
        set_render_dispatch_mode(0);
        pop_vu_register_states(1);
        queue_zbuf_register_update(2, 0);
        update_render_state_token_pair(2, state);
        render = g_render_data_base;
        if (!is_halted(render) && !is_side_frozen(render, task->side)) {
            f32 rate = task->time / task->duration;

            effect->widths[0] += effect->growth * frame_step();
            effect->widths[1] += effect->growth * frame_step();
            effect->widths[2] += effect->growth * frame_step();
            if (effect->widths[0] < 0.0f)
                effect->widths[0] = 0.0f;
            if (effect->widths[1] < 0.0f)
                effect->widths[1] = 0.0f;
            if (effect->widths[2] < 0.0f)
                effect->widths[2] = 0.0f;
            if (rate <= 0.5f)
                slot->alpha = slot->first_alpha * (1.0f - 2.0f * rate) + 2.0f * (slot->middle_alpha * rate);
            else
                slot->alpha =
                    slot->middle_alpha * (2.0f * (1.0f - rate)) + slot->last_alpha * (2.0f * rate - 1.0f);
            scale_normalize_xyz_copy_and_return_length(effect->speed, movement, slot->direction);
            vu_add(slot->position, slot->position, movement);
            {
                f32 *matrix = D_0053FB50[effect->slot].matrix;

                save_vu_matrix_and_load_optional(matrix);
                vu_load_position(slot->position);
                vu_store_transform(matrix);
                vu_restore_transform();
            }
        }
    }
    prepare_dual_context_records(0);
}
