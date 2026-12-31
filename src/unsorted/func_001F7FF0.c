#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Work {
    s32 flag;
    u8 unknown_04[0xC];
    Vector position;
    f32 angle;
    s32 texture;
    void *model;
    u8 unknown_2C[0x54];
} Work;
typedef struct Record { u8 unknown_00[0x20]; u32 flags; u8 unknown_24[0xC]; Work work; } Record;
extern u8 *D_004D27CC[];
extern s32 D_004D27E0[];
extern s32 g_scene_resource_context_clear_target[];
extern f32 D_004279C8;
extern const char D_00420E68[];
extern s32 get_resource_header_entry(u8 *, s32);
extern Record *register_priority_ordered_record(u32, const char *, s32, void *, void *);
extern void *memset(void *, s32, u32);
extern void *create_ordered_resource_record_with_children(s32, u32, s32);
extern void func_001F4AF0(), func_001F4CA0(), func_001F4D50(), func_001F4E90();
extern void func_0020C220(void *, void *, s32);
extern void func_0020C030(void *, void *, s32);
extern f32 normalize_vector3_in_place(void *);
extern void build_half_angle_quaternion(void *, const void *, const void *);
extern double func_0011F580(double, double);
static inline void vu_add_to(void *vector, void *out)
{
    asm volatile {
        lqc2 vf1, 0(out)
        lqc2 vf2, 0(vector)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(out)
    }
}
void func_001F7FF0(void *unused, Vector *position, Vector *direction, s32 flags)
{
    s32 slide_number = 4;
    u8 *resource = D_004D27CC[0];
    s32 bound_number = 7;
    s32 number;
    void *model;
    Record *record;
    Work *work;

    if (flags & 4) {
        slide_number += 0x100;
        bound_number += 0x100;
    }
    slide_number += D_004D27E0[0] * 0x80;
    bound_number += D_004D27E0[0] * 0x80;
    model = 0;
    number = get_resource_header_entry(resource, slide_number);
    if (g_scene_resource_context_clear_target[0] == 0 && (position->x < -D_004279C8 || !(position->x <= D_004279C8) || !(position->z <= D_004279C8)))
        number = 0;
    if (number != 0)
        model = create_ordered_resource_record_with_children(number, 0x2000001, 0);
    if (model != 0) {
        record = register_priority_ordered_record(0x85000000, D_00420E68, 0, func_001F4AF0, func_001F4CA0);
        record->flags &= 0x8000;
        record->flags |= 0x8000;
        memset(&record->work, 0, sizeof(Work));
        record->work.model = model;
        work = &record->work;
        work->texture = get_resource_header_entry(D_004D27CC[0], 0x280);
        vu_copy(&work->position, position);
        work->position.y += 0.1f;
        {
            Vector flat = *direction;

            flat.y = 0.0f;
            normalize_vector3_in_place(&flat);
            work->angle = func_0011F580(flat.z, flat.x) - 1.5707964f;
        }
        work->flag = flags & 2;
    }
    number = get_resource_header_entry(resource, bound_number);
    model = 0;
    if (number != 0)
        model = create_ordered_resource_record_with_children(number, 0x2000001, 0);
    if (model != 0) {
        func_0020C220(model, position, 0);
        {
        Vector up = {0.0f, 1.0f, 0.0f, 1.0f};
        Vector base = {0.0f, 1.0f, 0.0f, 1.0f};
        Vector normal;
        Vector rotation;

        vu_negate(&normal, direction);
        normal.y = 0.0f;
        normalize_vector3_in_place(&normal);
        vu_add_to(&up, &normal);
        normalize_vector3_in_place(&normal);
        vu_clear(&rotation);
        build_half_angle_quaternion(&rotation, &base, &normal);
        func_0020C030(model, &rotation, 0);
        }
        record = register_priority_ordered_record(0x85000000, D_00420E68, 0, func_001F4D50, func_001F4E90);
        record->flags &= ~0x800;
        record->flags |= 0x800;
        memset(&record->work, 0, sizeof(Work));
        record->work.model = model;
        work = &record->work;
        work->texture = get_resource_header_entry(D_004D27CC[0], 0x280);
        work->flag = flags & 2;
    }
}
