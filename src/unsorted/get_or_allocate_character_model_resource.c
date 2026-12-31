#include "m2c_prelude.h"
typedef struct Model Model;
typedef struct Auxiliary { u8 unknown_00[0x3C]; void *request; } Auxiliary;
typedef struct Record { s32 file_id; s32 auxiliary; Model *models; } Record;
struct Model {
    u8 unknown_00[0x48];
    void *descriptor;
    void *motion;
    s32 name_index;
    Record *record;
    Auxiliary *auxiliary;
    u8 unknown_5C[4];
    s32 code;
    u8 unknown_64[8];
    void *file_request;
    void *last_request;
    s32 unknown_74;
    s32 owner;
    s32 use_count;
    Model *previous;
    Model *next;
};
typedef struct Costume { s16 name_index; s8 first_record; u8 unknown_03[5]; } Costume;
typedef struct Character { u8 unknown_00[5]; s8 costume_count; u8 unknown_06[2]; Record *records; u8 unknown_0C[4]; Costume costumes[10]; } Character;
extern Character D_00400210[];
extern Costume D_00400220[][12];
extern u32 resource_descriptor_storage_size(void *);
extern u32 motion_object_storage_size(void *, u32);
extern void *allocate_pool_block(s32, u32, const char *, s32);
extern void *memset(void *, s32, u32);
extern s32 func_002A3950(s32, s32, s32);
extern Auxiliary *load_character_auxiliary_resource_set(s32);
extern void *queue_file_read_by_id(s32, u8 *, s32);
extern const char D_00420650[];
static inline s32 get_record_index(s32 character, s32 costume, s32 kind)
{
    s32 index = D_00400220[character][costume].first_record;

    return index != -1 ? index + kind * D_00400210[character].costume_count : -1;
}
static inline Record *get_record(s32 character, s32 costume, s32 kind)
{
    return get_record_index(character, costume, kind) >= 0 ? &D_00400210[character].records[get_record_index(character, costume, kind)] : 0;
}
Model *get_or_allocate_character_model_resource(s32 character, s32 costume, s32 kind, s32 owner)
{
    u32 descriptor[12];
    u32 motion[8];
    Model *created;
    Model *model;
    Record *record;
    u32 size;
    u32 descriptor_size;
    u32 motion_size;

    record = get_record(character, costume, kind);

    record = get_record(character, costume, kind);
    if (record == 0)
        return 0;
    for (model = record->models; model != 0; model = model->next) {
        if (model->owner == owner) {
            model->use_count++;
            return model;
        }
    }
    descriptor[4] = 0x80;
    motion[4] = 0x80;
    descriptor_size = (resource_descriptor_storage_size(descriptor) + 15) & ~15;
    motion_size = (motion_object_storage_size(motion, 2) + 15) & ~15;
    size = motion_size + (descriptor_size + 0x90);
    created = allocate_pool_block(size, 1, D_00420650, 0xB6);

    memset(created, 0, size);
    created->descriptor = (u8 *)created + 0x90;
    created->motion = (u8 *)(descriptor_size + (u32)created) + 0x90;
    created->record = record;
    created->last_request = 0;
    created->unknown_74 = 0;
    created->name_index = func_002A3950(character, costume, kind);
    created->owner = owner;
    created->use_count = 1;
    created->previous = 0;
    created->next = record->models;
    if (created->next != 0)
        created->next->previous = created;
    record->models = created;
    if (record->file_id != -1)
        created->last_request = created->file_request = queue_file_read_by_id(record->file_id, 0, 1);
    created->auxiliary = load_character_auxiliary_resource_set(record->auxiliary);
    if (created->auxiliary != 0 && created->auxiliary->request != 0)
        created->last_request = created->auxiliary->request;
    created->code = ((character + 1) << 16) + 0x1000000 + ((costume + 1) << 12) + ((kind + 1) << 8);
    return created;
}
