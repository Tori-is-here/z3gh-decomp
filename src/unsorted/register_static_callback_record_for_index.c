#include "m2c_prelude.h"

typedef struct Joint {
    s8 kind;
    u8 unknown_01[0x1F];
} Joint;

typedef struct Mesh {
    u8 unknown_00[0x10];
    s32 count;
    u8 unknown_14[8];
    Joint *joints;
} Mesh;

typedef struct Archive {
    u8 unknown_00[0x1C];
    Mesh **meshes;
} Archive;

typedef struct Object {
    s32 unknown_00;
    Archive **archive;
    u8 unknown_08[0x18];
} Object;

typedef struct Scene {
    u8 unknown_00[0xC];
    Object *objects;
    u8 unknown_10[0x14];
} Scene;

typedef struct Key {
    s32 number;
    u8 unknown_04[0xC];
} Key;

typedef struct Work {
    const Key *key;
    u8 unknown_04[0xC];
    u8 unknown_10[0x10];
    u8 unknown_20[0x10];
    u8 unknown_30[0x50];
} Work;

typedef struct Record {
    u8 unknown_00[0x20];
    u32 flags;
    u8 unknown_24[0xC];
    Work work;
} Record;

typedef struct Script {
    const Key *keys;
    u8 unknown_04[0x1C];
} Script;

typedef struct Stage {
    Script scripts[2];
    u8 unknown_40[0x1C];
} Stage;

extern const char D_00420EF8[];
extern s32 g_scene_resource_context_clear_target[], D_004D27E0[];
extern Scene *D_004D27D4[];
extern Stage D_00403CD0[];
extern Record *register_priority_ordered_record(u32, const char *, void *, void (*)(), void (*)());
extern void *memset(void *, s32, u32);
extern void func_001F60F0(), func_001F62C0(), func_001F6540(), func_001F66D0();

static inline u32 mesh_flags(Mesh *mesh)
{
    u32 flags = 0;
    s32 i;

    if (mesh) {
        for (i = 0; i < mesh->count; i++) {
            if (mesh->joints[i].kind == 'X')
                flags |= 0x200;
        }
    }
    return flags;
}

static inline Object *find_object(s32 side, s32 number)
{
    void *scenes = D_004D27D4[0];

    return &((Scene *)scenes)[side].objects[number];
}

void register_static_callback_record_for_index(s32 number)
{
    s32 stage = g_scene_resource_context_clear_target[0];
    s32 side = D_004D27E0[0];
    Object *object = find_object(side, number);
    const Key *list = D_00403CD0[stage].scripts[side].keys;
    Record *record;
    u32 flags;
    s32 i;

    if (list) {
        for (i = 0; list[i].number >= 0;) {
            const Key *key = &list[i];

            if (number == key->number) {
                Work *work;

                record = register_priority_ordered_record(0x81000000, D_00420EF8, object, func_001F60F0,
                                                          func_001F62C0);
                work = &record->work;
                memset(work, 0, sizeof(Work));
                work->key = key;
                memset(work->unknown_10, 0, 0x10);
                memset(work->unknown_20, 0, 0x10);
                while (number == key->number) {
                    key++;
                    i++;
                }
            } else {
                i++;
            }
        }
    } else {
        record =
            register_priority_ordered_record(0x81000000, D_00420EF8, object, func_001F6540, func_001F66D0);
        memset(&record->work, 0, sizeof(Work));
    }
    record->flags &= ~0x20;
    record->flags |= 0x20;
    flags = mesh_flags((*object->archive)->meshes[0]);
    record->flags &= ~flags;
    record->flags |= flags;
}
