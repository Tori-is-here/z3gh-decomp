#include "m2c_prelude.h"
#include "vu_inline.h"
typedef struct Vector { f32 x, y, z, w; } Vector;
typedef struct Bone { u8 unknown_00[0x30]; s32 unknown_30[3]; s32 unknown_3C; } Bone;
typedef struct Key { s32 frame; s32 unknown_04[2]; f32 time; Bone *bones; } Key;
typedef struct Clip { u8 unknown_00[8]; s32 frames; } Clip;
typedef struct Set { u8 unknown_00[0x14]; Clip *clip; } Set;
typedef struct Motion { u8 unknown_000[0x418]; s32 bones; Key key; u8 unknown_430[0x3C]; Set *set; } Motion;
typedef struct Work { s32 flag; s32 unknown_04; s32 resource; void *descriptor; void *record; Motion *motion; u8 unknown_18[8]; Vector position; s32 last; u8 unknown_34[0x4C]; } Work;
typedef struct Record { u8 unknown_00[0x20]; s32 flags; u8 unknown_24[0xC]; Work work; } Record;
extern u8 *D_004D27CC[];
extern s32 D_004D27E0[];
extern const char D_00420DB8[], D_00420DA8[];
extern f32 query_collision_height(s32, f32, f32);
extern s32 get_resource_header_entry(u8 *, s32);
extern Record *register_priority_ordered_record(u32, const char *, s32, void *, void *);
extern void *memset(void *, s32, u32);
extern void *initialize_resource_descriptor(s32, void *);
extern Motion *create_motion_object(void *, u32, void *);
extern void populate_object_resource_match_indices(Motion *, u32, s32);
extern void apply_render_parameter_pair_if_second_nonzero(Motion *, f32, f32);
extern void *create_ordered_resource_record_with_children(s32, u32, s32);
extern void func_0020C160(void *, void *);
extern void func_001F3FD0(), func_001F41C0(), func_001F42D0(), func_001F4430();
static inline void reset_key(Motion *motion)
{
    Key *key = &motion->key;
    s32 i;
    if (key->frame != 0x10000) {
        for (i = 0; i < motion->bones; i++) {
            key->bones[i].unknown_30[0] = -1;
            key->bones[i].unknown_30[1] = -1;
            key->bones[i].unknown_30[2] = -1;
        }
        key->time = -1.0f;
    }
    key->frame = 0x10000;
}
void func_001F6FC0(void *unused, void *source, void *unused2, s32 flags)
{
    Vector position;
    u8 *resource = D_004D27CC[0];
    s32 clip;
    s32 model;
    s32 texture;
    s32 number;
    Record *record;
    Work *work;
    vu_copy(&position, source);
    position.y = query_collision_height(0, position.x, position.z);
    number = D_004D27E0[0] * 0x80 + 0x6B;
    if (flags & 4)
        number += 0x100;
    clip = get_resource_header_entry(resource, number);
    number = D_004D27E0[0] * 0x80 + 0x6C;
    if (flags & 4)
        number += 0x100;
    model = get_resource_header_entry(resource, number);
    number = D_004D27E0[0] * 0x80 + 0x6D;
    if (flags & 4)
        number += 0x100;
    texture = get_resource_header_entry(resource, number);
    if (model && clip && texture) {
        record = register_priority_ordered_record(0x85000000, D_00420DB8, 0, func_001F3FD0, func_001F41C0);
        record->flags = 0x4800;
        memset(&record->work, 0, 0x80);
        work = &record->work;
        vu_copy(&record->work.position, &position);
        record->work.resource = texture;
        work->descriptor = initialize_resource_descriptor(model, 0);
        work->motion = create_motion_object(work->descriptor, 0, 0);
        populate_object_resource_match_indices(work->motion, 0, clip);
        reset_key(work->motion);
        *(s32 *)((u8 *)work->motion + 0x424) = 0;
        apply_render_parameter_pair_if_second_nonzero(work->motion, 0.0f, 1.0f);
        work->last = work->motion->set->clip->frames - 1;
        work->flag = flags & 2;
    }
    texture = get_resource_header_entry(resource, 0x280);
    number = D_004D27E0[0] * 0x80 + 0x64;
    if (flags & 4)
        number += 0x100;
    model = get_resource_header_entry(resource, number);
    clip = get_resource_header_entry(resource, 0x204);
    if (model && texture && clip) {
        void *ordered = create_ordered_resource_record_with_children(model, 0x2000001, 0);
        func_0020C160(ordered, &position);
        record = register_priority_ordered_record(0x85000000, D_00420DA8, 0, func_001F42D0, func_001F4430);
        record->flags = 0x4800;
        memset(&record->work, 0, 0x80);
        record->work.record = ordered;
        work = &record->work;
        work->descriptor = initialize_resource_descriptor(clip, 0);
        work->resource = texture;
        work->flag = flags & 2;
    }
}
