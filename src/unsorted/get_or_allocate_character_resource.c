#include "m2c_prelude.h"

typedef struct Resource {
    u8 unknown_00[0x18];
    u8 *descriptor;
    u8 *motion;
    u8 unknown_20[0x60];
    void *entry;
    u8 unknown_84[0xC];
    s32 file;
    s32 loading;
    s32 unknown_98;
    s32 variant;
    s32 references;
    struct Resource *previous;
    struct Resource *next;
    u8 unknown_AC[4];
} Resource;

typedef struct Entry {
    s32 file;
    Resource *list;
} Entry;

typedef struct Kind {
    u8 unknown_0[3];
    s8 first;
    u8 unknown_4[4];
} Kind;

typedef struct Character {
    u8 unknown_00[0x16];
    s8 stride;
    u8 unknown_17[5];
    Entry *entries;
    Kind kinds[8];
} Character;

typedef struct ResourceDescriptor {
    u8 unknown_00[0x10];
    s32 count;
    u8 unknown_14[0x10];
} ResourceDescriptor;

typedef struct MotionDescriptor {
    u8 unknown_00[0x10];
    s32 count;
    s32 unknown_14;
} MotionDescriptor;

extern Character D_00400200[];
extern u32 resource_descriptor_storage_size(void *);
extern u32 motion_object_storage_size(void *, u32);
extern void *allocate_character_resource_block(s32, s32);
extern void *memset(void *, s32, u32);
extern s32 queue_character_resource_file(s32, s32, s32, s32);

static inline s32 entry_index(s32 character, s32 kind, s32 number)
{
    s32 first = D_00400200[character].kinds[kind].first;
    return first != -1 ? first + number * D_00400200[character].stride : -1;
}

static inline Entry *find_entry(s32 character, s32 kind, s32 number)
{
    s32 index = entry_index(character, kind, number);
    Entry *entry = NULL;
    if (index >= 0)
        entry = &D_00400200[character].entries[entry_index(character, kind, number)];
    return entry;
}

/* Finds the resource of a character for one variant, or creates it and queues its file. */
Resource *get_or_allocate_character_resource(s32 character, s32 kind, s32 number, s32 variant)
{
    s32 descriptor_size;
    u32 size;
    ResourceDescriptor descriptor;
    u32 motion_size;
    Resource *created;
    MotionDescriptor motion;
    Resource *resource;
    Entry *entry;
    entry = find_entry(character, kind, number);
    if (entry == NULL)
        return NULL;
    for (resource = entry->list; resource != NULL; resource = resource->next) {
        if (resource->variant == variant) {
            resource->references++;
            return resource;
        }
    }
    descriptor.count = 0x10;
    motion.count = 0x10;
    descriptor_size = (resource_descriptor_storage_size(&descriptor) + 15) & ~15;
    motion_size = (motion_object_storage_size(&motion, 0) + 15) & ~15;
    size = motion_size + (descriptor_size + 0xB0);
    created = allocate_character_resource_block(2, size);
    memset(created, 0, size);
    created->descriptor = (u8 *)created + 0xB0;
    created->motion = (u8 *)(descriptor_size + (u32)created) + 0xB0;
    created->entry = entry;
    created->loading = 0;
    created->unknown_98 = 0;
    created->variant = variant;
    created->references = 1;
    created->previous = NULL;
    created->next = entry->list;
    if (created->next != NULL)
        created->next->previous = created;
    entry->list = created;
    if (entry->file != -1)
        created->loading = created->file = queue_character_resource_file(2, entry->file, 0, 0);
    return created;
}
