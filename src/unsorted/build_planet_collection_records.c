#include "m2c_prelude.h"

typedef struct Slot {
    s32 unknown_00;
    s32 value;
} Slot;

typedef struct Archive {
    u8 unknown_00[0x20];
    s32 texture_count;
} Archive;

typedef struct Model {
    Archive *archive;
    s32 count;
    Slot slots[1];
} Model;

typedef struct Object {
    s32 unknown_00;
    Model *model;
} Object;

typedef struct Record {
    u8 unknown_00[0xC];
    Object *object;
    u8 unknown_10[0x14];
} Record;

typedef struct Collection {
    s32 unknown_00;
    s32 count;
    u8 unknown_08[0x18];
    s32 *resources;
} Collection;

typedef struct Script {
    u8 unknown_00[0xC];
    s32 value;
    u8 unknown_10[0x10];
} Script;

typedef struct Stage {
    u8 unknown_00[0x1C];
    Script scripts[2];
} Stage;

extern const Stage D_00403CA0[];
extern const char D_00420F08[];
extern s32 g_scene_resource_context_clear_target[];
extern void *allocate_pool_block(u32, s32, const char *, s32);
extern void initialize_planet_collection_record(s32, s32, Record *);
extern void *memset(void *, s32, u32);

static inline void set_slot(Slot *slots, s32 index, s32 value)
{
    slots[index].unknown_00 = value;
}

static inline void set_model_slot(Model *model, s32 index, s32 value)
{
    set_slot(model->slots, index, value);
}

/* Creates one record per planet and gives the textures of each planet the values of the current stage. */
Record *build_planet_collection_records(Collection *collection)
{
    s32 i;
    Record *records;
    if (collection->count <= 0)
        return NULL;
    records = allocate_pool_block(collection->count * sizeof(Record), 0, D_00420F08, 0x5F6);
    memset(records, 0, collection->count * sizeof(Record));
    for (i = 0; i < collection->count; i++) {
        Record *record = &records[i];
        Model *model;
        initialize_planet_collection_record(i, collection->resources[i], record);
        model = record->object->model;
        if (model->archive->texture_count > 1) {
            s32 j;
            s32 offset = i * 0x20;
            for (j = 0; j < (model = records[i].object->model)->count; j++) {
                Stage *stage = (Stage *)((u8 *)D_00403CA0 + offset +
                                         *(volatile s32 *)g_scene_resource_context_clear_target * 0x5C);
                set_model_slot(model, j, stage->scripts[0].value);
            }
        }
    }
    return records;
}
