#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Actor {
    u8 unknown_0000[0x40];
    f32 position[4];
    u8 unknown_0050[0x10];
    f32 center[4];
    u8 unknown_0070[0x10];
    f32 target[4];
    u8 unknown_0090[0x5C0];
    f32 root[4];
    u8 unknown_0660[0x534];
    f32 *height;
    u8 unknown_0B98[0x114];
    s16 state;
    u8 unknown_0CAE[0x134A];
    s8 unknown_1FF8;
    s8 is_flying;
    u8 unknown_1FFA[0x36];
} Actor;

typedef struct RenderData {
    u8 unknown_0000[0x830];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 count;
    u8 unknown_891C[0x1C];
    s32 mode;
    u8 unknown_893C[0x48];
    s16 paused;
    u8 unknown_8986[0x16B];
    s8 locked;
} RenderData;

extern RenderData *g_render_data_base;
extern s32 g_scene_resource_context_clear_target[];
extern f32 measure_maximum_context_planar_distance(Actor *);
extern f32 scale_normalize_xyz_copy_and_return_length(f32, void *, void *);
extern void apply_masked_motion_matrix_offsets(void *, s32);

static inline void settle(Actor *actor)
{
    apply_masked_motion_matrix_offsets(actor->root, 1);
    vu_copy(actor->target, actor->root);
    actor->target[1] += *actor->height;
    vu_copy(actor->center, actor->root);
    if (!actor->is_flying)
        actor->center[1] = actor->position[1];
    else
        actor->center[1] = actor->position[1] + *actor->height;
}

void func_001E4E20(void)
{
    RenderData *data = g_render_data_base;
    s32 weights[4];
    f32 difference[4];
    f32 distance;
    Actor *near;
    Actor *far;
    s32 single;
    Actor *first;
    s32 i;
    if (data->paused)
        return;
    if (data->locked)
        return;
    if (data->mode != 3 && data->mode != 4 && data->mode != 5 && data->mode != 8)
        return;
    distance = measure_maximum_context_planar_distance(0);
    if (distance <= 150.0f)
        return;
    for (i = 0; i < data->count; i++) {
        switch (data->actors[i].state) {
        case 6:
        case 11:
            weights[i] = -1;
            break;
        case 3:
        case 12:
        case 25:
        case 26:
            weights[i] = 0;
            break;
        case 16:
            if (data->actors[i].unknown_1FF8 == -1) {
                if (g_scene_resource_context_clear_target[0] == 1)
                    weights[i] = 0;
                else
                    weights[i] = 2;
            } else {
                weights[i] = 0;
            }
            break;
        case 17:
        case 20:
        case 22:
        case 23:
        case 24:
            weights[i] = 2;
            break;
        default:
            weights[i] = 1;
            break;
        }
    }
    single = 0;
    first = &data->actors[0];
    near = first;
    far = &data->actors[1];
    if (weights[0] > weights[1]) {
        near = far;
        single = 1;
        far = first;
    } else if (weights[1] > weights[0]) {
        single = 1;
    }
    vu_subtract(difference, near->root, far->root);
    if (single) {
        scale_normalize_xyz_copy_and_return_length(distance - 150.0f, difference, difference);
        vu_subtract(near->position, near->position, difference);
        settle(near);
    } else {
        scale_normalize_xyz_copy_and_return_length(0.5f * (distance - 150.0f), difference, difference);
        vu_subtract(near->position, near->position, difference);
        vu_add(far->position, far->position, difference);
        settle(near);
        settle(far);
    }
}
