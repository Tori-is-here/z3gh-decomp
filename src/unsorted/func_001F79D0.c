#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Work {
    s32 flags;
    s32 unknown_04;
    void *effect;
    u8 unknown_0C[4];
    f32 position[4];
    f32 rotation[4];
    s32 texture;
    u8 unknown_34[4];
    void *record;
    u8 unknown_3C[0x44];
} Work;

typedef struct Record {
    u8 unknown_00[0x20];
    s32 flags;
    u8 unknown_24[0xC];
    Work work;
} Record;

extern u8 *D_004D27CC[];
extern const char D_00420E28[];
extern const char D_00420E38[];
extern s32 get_resource_header_entry(u8 *, s32);
extern Record *register_priority_ordered_record(u32, const char *, s32, void *, void *);
extern void *memset(void *, s32, u32);
extern void *create_ordered_resource_record_with_children(s32, u32, s32);
extern f32 normalize_xyz_copy_and_return_length(void *, const void *);
extern void build_half_angle_quaternion(f32 *, const void *, f32 *);
extern void func_0020C160(void *, const void *);
extern void func_0020BF40(void *, f32 *);
extern void func_001F46B0(), func_001F4810(), func_001F4F40(), func_001F5080();

static inline void *create_effect(u8 *resource, s32 id)
{
    s32 model = get_resource_header_entry(resource, id);
    void *effect = 0;

    if (model)
        effect = create_ordered_resource_record_with_children(model, 0x2000001, 0);
    return effect;
}

static inline void set_layer(Record *record, s32 layer)
{
    record->flags &= ~layer;
    record->flags |= layer;
}

static inline void turn(Work *work, f32 *direction)
{
    f32 normal[4];
    Vector axis = {0.0f, 0.0f, 1.0f, 1.0f};

    normalize_xyz_copy_and_return_length(normal, direction);
    build_half_angle_quaternion(work->rotation, &axis, normal);
}

static inline void turn_effect(Work *work, f32 *direction)
{
    f32 rotation[4];
    f32 normal[4];
    Vector axis = {0.0f, 1.0f, 0.0f, 1.0f};

    normalize_xyz_copy_and_return_length(normal, direction);
    build_half_angle_quaternion(rotation, &axis, normal);
    func_0020BF40(work->effect, rotation);
}

void func_001F79D0(void *unused, f32 *position, f32 *direction, s32 flags)
{
    u8 *resource = D_004D27CC[0];
    void *effect;
    Record *record;
    Work *work;

    effect = create_effect(resource, 0x200);
    if (effect) {
        record = register_priority_ordered_record(0x85000000, D_00420E28, 0, func_001F46B0, func_001F4810);
        set_layer(record, 0x800);
        memset(&record->work, 0, 0x80);
        record->work.record = effect;
        work = &record->work;
        work->texture = get_resource_header_entry(resource, 0x280);
        work->flags = flags;
        vu_copy(work->position, position);
        turn(work, direction);
    }
    effect = create_effect(resource, 0x201);
    if (effect) {
        record = register_priority_ordered_record(0x85000000, D_00420E38, 0, func_001F4F40, func_001F5080);
        set_layer(record, 0x800);
        memset(&record->work, 0, 0x80);
        record->work.effect = effect;
        work = &record->work;
        work->unknown_04 = get_resource_header_entry(resource, 0x280);
        work->flags = flags;
        func_0020C160(work->effect, position);
        turn_effect(work, direction);
    }
}
