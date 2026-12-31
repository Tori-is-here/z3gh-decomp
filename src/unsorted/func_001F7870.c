#include "m2c_prelude.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct AuraWork {
    s32 owner;
    s32 motion;
    s32 model;
    u8 unknown_0C[0x74];
} AuraWork;

typedef struct RenderRecord {
    u8 unknown_00[0x20];
    s32 flags;
    u8 unknown_24[0xC];
    AuraWork work;
} RenderRecord;

extern void func_0020BF40(s32, Vector *);
extern void func_0020C160(s32, s32);
extern void build_half_angle_quaternion(Vector *, Vector *, Vector *);
extern s32 create_ordered_resource_record_with_children(s32, s32, s32);
extern s32 get_resource_header_entry(s32, s32);
extern void *memset(void *, s32, u32);
extern void normalize_xyz_copy_and_return_length(Vector *, Vector *);
extern RenderRecord *register_priority_ordered_record(u32, const char *, s32, void (*)(void), void (*)(void));
extern Vector D_00404440;
extern char D_00420E18[];
extern s32 D_004D27CC[];
extern void func_001F4F40(void);
extern void func_001F5080(void);

static inline s32 create_model(s32 resource, s32 id)
{
    s32 entry = get_resource_header_entry(resource, id);
    return entry != 0 ? create_ordered_resource_record_with_children(entry, 0x02000001, 0) : 0;
}

/* Creates an aura model at a place, turned to a direction, with a record that draws it. */
void func_001F7870(s32 unused, s32 position, Vector *direction, s32 owner)
{
    s32 model;
    RenderRecord *record;
    AuraWork *work;
    Vector rotation;
    Vector target;
    Vector axis;
    s32 resource = D_004D27CC[0];
    model = create_model(resource, 0x202);
    if (model == 0)
        return;
    record = register_priority_ordered_record(0x85000000, D_00420E18, 0, func_001F4F40, func_001F5080);
    record->flags &= ~0x800;
    record->flags |= 0x800;
    memset(&record->work, 0, sizeof(AuraWork));
    record->work.model = model;
    work = &record->work;
    work->motion = get_resource_header_entry(resource, 0x280);
    work->owner = owner;
    func_0020C160(work->model, position);
    axis = D_00404440;
    normalize_xyz_copy_and_return_length(&target, direction);
    build_half_angle_quaternion(&rotation, &axis, &target);
    func_0020BF40(work->model, &rotation);
}
