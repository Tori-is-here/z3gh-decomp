#include "m2c_prelude.h"
#include "vu_inline.h"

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

typedef struct Slot {
    s32 value;
    s32 unknown_04;
} Slot;

typedef struct Model {
    Archive *archive;
    s32 count;
    Slot slots[1];
} Model;

typedef struct Object {
    s32 unknown_00;
    Model *model;
    u8 unknown_08[0x18];
} Object;

typedef struct Header {
    u8 unknown_00[0x80];
    s32 model_count;
    s32 static_count;
    s32 dynamic_count;
    s32 prop_count;
    s32 count;
} Header;

typedef struct Scene {
    s32 unknown_00;
    Header *header;
    s32 unknown_08;
    Object *objects;
    u8 unknown_10[0x14];
} Scene;

typedef struct Light {
    u8 unknown_00[0x10];
} Light;

typedef struct Work {
    u8 unknown_00[0x10];
    f32 position[4];
    const Light *light;
    s32 unknown_24;
    void *resource;
    u8 unknown_2C[0x54];
} Work;

typedef struct Record {
    u8 unknown_00[0x20];
    u32 flags;
    u8 unknown_24[0xC];
    Work work;
} Record;

typedef struct Script {
    s32 unknown_00;
    s32 unknown_04;
    s32 light;
    u8 unknown_0C[0x14];
} Script;

typedef struct Stage {
    u8 unknown_00[0x1C];
    Script scripts[2];
} Stage;

extern void (*const D_004042C0[])(void);
extern const char D_00420EC8[];
extern const char D_00420EF0[];
extern const char D_00420F00[];
extern s32 g_scene_resource_context_clear_target[];
extern s32 D_004D27E0[];
extern Scene *D_004D27D4[];
extern void *D_004D27CC[];
extern const Light D_004036D0[];
extern Stage D_00403CA0[];
extern void func_001F3850();
extern void func_001F3C90();
extern void func_001F5DE0();
extern void func_001F5F70();
extern void func_001F6850();
extern void func_001F69E0();
extern void *get_resource_header_entry(void *, s32);
extern void initialize_effect_template_records_for_mask(u32);
extern void *memset(void *, s32, u32);
extern void prepare_dual_context_records(s32);
extern void register_dynamic_callback_record_for_index(s32);
extern Record *register_priority_ordered_record(u32, const char *, void *, void (*)(), void (*)());
extern void register_static_callback_record_for_index(s32);

static inline void register_ground_records(void)
{
    Scene *scene = &D_004D27D4[0][D_004D27E0[0]];
    s32 i;
    for (i = 0; i < scene->header->model_count; i++) {
        Object *object = &D_004D27D4[0][D_004D27E0[0]].objects[i];
        Record *record;
        Model *model = object->model;
        Mesh *mesh;
        s32 flags;
        s32 j;
        s32 k;
        for (k = 0; k < model->count; k++)
            model->slots[k].value = 0;

        record =
            register_priority_ordered_record(0x80000000, D_00420F00, object, func_001F6850, func_001F69E0);
        record->flags &= ~0x10;
        record->flags |= 0x10;
        mesh = object->model->archive->meshes[0];
        flags = 0;
        if (mesh != NULL) {
            for (j = 0; j < mesh->count; j++) {
                if (mesh->joints[j].kind == 'X')
                    flags |= 0x200;
            }
        }
        record->flags &= ~flags;
        record->flags |= flags;
    }
}

static inline void set_flags(Record *record, u32 mask, u32 flags)
{
    record->flags &= ~mask;
    record->flags |= flags;
}

static inline void register_background_records(void)
{
    Scene *scene;
    s32 count;
    Header *header;
    s32 i;
    s32 end;
    scene = D_004D27D4[0] + D_004D27E0[0];
    header = scene->header;
    count = header->prop_count;
    i = header->model_count + header->static_count;
    end = count + i;
    for (; i < end; i++) {
        s32 j;
        Object *object;
        u32 flags;
        Mesh *mesh;
        Record *record;
        object = &D_004D27D4[0][D_004D27E0[0]].objects[i];
        record =
            register_priority_ordered_record(0x81000000, D_00420EF0, object, func_001F5DE0, func_001F5F70);

        set_flags(record, 0x40, 0x40);
        mesh = (Mesh *)(s32)((Object *)object)->model->archive->meshes[0];
        flags = 0;
        if (mesh != NULL) {
            for (j = 0; j < mesh->count; j++) {
                if (mesh->joints[j].kind == 'X')
                    flags |= 0x200;
            }
        }
        set_flags(record, flags, flags);
    }
}

static inline s32 get_first_dynamic(Header *header, s32 end)
{
    return end - header->dynamic_count;
}

static inline void register_lens_flare(void)
{
    const Stage *stage = &D_00403CA0[g_scene_resource_context_clear_target[0]];
    Record *record;
    Work *work;
    const Script *script = &stage->scripts[D_004D27E0[0]];
    if (script->light < 0)
        return;
    record = register_priority_ordered_record(0x86000000, D_00420EC8, NULL, func_001F3850, func_001F3C90);
    record->flags = 0x2800;
    work = &record->work;
    memset(work, 0, sizeof(Work));
    work->resource = get_resource_header_entry(D_004D27CC[0], 0x280);
    work->light = &D_004036D0[script->light];
    vu_clear(work->position);
    work->position[2] = -1.0f;
}

/* Registers the callback records for everything in the current scene: ground, static objects, background,
 * dynamic objects and the lens flare. Some scenes have a function of their own for it. */
void func_001FAEC0(void)
{
    initialize_effect_template_records_for_mask(0x3C00);
    prepare_dual_context_records(1);
    if (D_004042C0[g_scene_resource_context_clear_target[0]] != NULL) {
        D_004042C0[g_scene_resource_context_clear_target[0]]();
    } else {
        register_ground_records();
        {
            s32 index = D_004D27E0[0];
            Scene *scene = D_004D27D4[0] + index;
            Header *header = scene->header;
            s32 count = header->static_count;
            s32 i = header->model_count;
            s32 end = count + i;
            while (i < (s32)end) {
                register_static_callback_record_for_index(i);
                i++;
            }
        }
        register_background_records();
        {
            s32 index = D_004D27E0[0];
            Scene *scene = D_004D27D4[0] + index;
            Header *header = scene->header;
            /* The casts and brackets change nothing but the registers; they are needed for the match. */
            s32 end = (((((s32)(u32)((((Header *)header)->count))))));
            s32 i = end - header->dynamic_count;
            for (; i < end; i++)
                register_dynamic_callback_record_for_index(i);
        }
        register_lens_flare();
    }
}
