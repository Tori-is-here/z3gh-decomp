#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct Resource {
    u32 flags;
    u8 unknown_04[0xC];
    f32 center[3];
    f32 radius;
} Resource;

typedef struct ResourceList {
    s32 count;
    u32 offsets;
} ResourceList;

typedef struct Packet {
    u32 tag;
    u32 next;
} Packet;

typedef s32 (*Callback)(Resource *);
extern u8 D_00412490[], D_00412610[];
extern Callback D_00434740[];
extern u8 *D_00427EA8;
extern s32 D_00427ED4;
extern u32 g_mode_render_state_word_a_00427920, g_mode_render_state_word_b_00427ED0;
extern void save_vu_matrix_and_load_optional(const void *);
extern s32 default_transform_resource_list_callback(Resource *);
extern s32 is_transform_position_rejected_by_bounds(void *, Vector *, f32);
extern u32 build_transform_resource_packets(Resource *, u32, u32);
extern void func_00139BB0(void *, s32, f32);

static inline void store_matrix(void *dst)
{
    asm volatile {
        sqc2 vf28, 0(dst)
        sqc2 vf29, 0x10(dst)
        sqc2 vf30, 0x20(dst)
        sqc2 vf31, 0x30(dst)
    }
}

static inline void swap_matrices(void)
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

static inline void transform_point(void *out, void *in)
{
    void *dst = out;
    void *src = in;

    asm volatile {
        lqc2 vf1, 0(src)
        vmulax.xyzw ACC, vf28, vf1x
        vmadday.xyzw ACC, vf29, vf1y
        vmaddaz.xyzw ACC, vf30, vf1z
        vmaddw.xyzw vf1, vf31, vf0w
        sqc2 vf1, 0(dst)
    }
}

u32 process_transform_resource_list(ResourceList *resources, Packet **tail)
{
    s32 *offset;
    ResourceList *list;
    s32 count;
    Callback callback;
    u32 set;
    u32 kept;
    Packet **cursor;
    Resource *resource;
    u32 first;
    Vector center;
    s32 state;

    list = resources;
    cursor = tail;

    first = 0;
    store_matrix(D_00412490);
    save_vu_matrix_and_load_optional(D_00412610);
    swap_matrices();
    callback = D_00434740[0];
    if (callback == NULL) {
        callback = default_transform_resource_list_callback;
    }
    count = list->count;
    offset = (s32 *)((u8 *)list + list->offsets);
    if (D_00427ED4 != 0) {
        kept = g_mode_render_state_word_a_00427920 | 0x80;
        set = ~g_mode_render_state_word_a_00427920 & g_mode_render_state_word_b_00427ED0;
    } else {
        kept = g_mode_render_state_word_a_00427920 & ~0x80;
        set = ~kept & g_mode_render_state_word_b_00427ED0 & ~0x80;
    }
    if (count > 0) {
        do {
            count--;
            resource = (Resource *)((u8 *)list + *offset++);
            transform_point(&center, resource->center);
            swap_matrices();
            transform_point(&center, &center);
            swap_matrices();
            if (resource->radius != 0.0f &&
                is_transform_position_rejected_by_bounds(NULL, &center, resource->radius)) {
                continue;
            }
            if (callback(resource)) {
                continue;
            }
            state = set | (resource->flags & kept);
            if (state >= 0) {
                if (first != 0) {
                    (*cursor)->next = build_transform_resource_packets(resource, kept, set);
                } else {
                    first = build_transform_resource_packets(resource, kept, set);
                }
                *cursor = (Packet *)(D_00427EA8 - 0x10);
            } else {
                func_00139BB0(resource, state, 1000.0f * (center.z + resource->radius));
            }
        } while (count > 0);
        if (first != 0) {
            (*cursor)->tag = 0x60000000;
            return first;
        }
    }
    return 0;
}
