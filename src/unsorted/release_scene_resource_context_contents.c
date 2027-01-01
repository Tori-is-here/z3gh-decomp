#include "m2c_prelude.h"

/* Releases everything that a scene resource context holds: the resources of
 * every group, the single resources, the open file requests and the files. */

typedef struct ResourceEntry {
    u32 flags;
    void *buffer;
    void **data;
    void **secondary;
    void *extra;
    u8 unknown_14[12];
} ResourceEntry;

typedef struct ResourceGroup {
    u32 unknown_00[2];
    s32 count;
    ResourceEntry *entries;
    u8 unknown_10[20];
} ResourceGroup;

typedef struct ResourceHeader {
    u32 unknown_00;
    s32 group_count;
} ResourceHeader;

typedef struct SceneResources {
    u32 unknown_00;
    void *requests[4];
    u8 unknown_14[8];
    void *combined;
    ResourceHeader *header;
    void *block24;
    void *block28;
    void *block2C;
    void *block30;
    ResourceGroup *groups;
    s32 entry_count;
    ResourceEntry *entries;
} SceneResources;

extern void release_file_request(void *, s32);
extern void release_pool_block(void *);

static inline void release_resource_entry(void *data)
{
    ResourceEntry *entry = data;

    if (entry->data) {
        release_pool_block(*entry->data);
        if (entry->data)
            release_pool_block(entry->data);
    }
    if (entry->secondary) {
        if (*entry->secondary)
            release_pool_block(*entry->secondary);
        if (entry->secondary)
            release_pool_block(entry->secondary);
    }
    if (entry->extra) {
        if (entry->extra)
            release_pool_block(entry->extra);
    }
    if (entry->buffer)
        release_pool_block(entry->buffer);
}

static inline void release_request(SceneResources *context, s32 index)
{
    if (context->requests[index]) {
        release_file_request(context->requests[index], 0);
        context->requests[index] = NULL;
    }
}

void release_scene_resource_context_contents(void *data)
{
    SceneResources *context = data;
    s32 i;
    s32 j;

    if (context->groups) {
        for (i = 0; i < context->header->group_count; i++) {
            for (j = 0; j < context->groups[i].count; j++)
                release_resource_entry(&context->groups[i].entries[j]);
            if (context->groups[i].entries)
                release_pool_block(context->groups[i].entries);
        }
        if (context->groups)
            release_pool_block(context->groups);
        context->groups = NULL;
    }

    if (context->entries) {
        for (i = 0; i < context->entry_count; i++)
            release_resource_entry(&context->entries[i]);
        if (context->entries)
            release_pool_block(context->entries);
        context->entries = NULL;
    }

    release_request(context, 0);
    release_request(context, 1);
    release_request(context, 2);
    release_request(context, 3);

    if (context->combined) {
        if (context->combined)
            release_pool_block(context->combined);
    } else {
        if (context->header)
            release_pool_block(context->header);
        if (context->block24)
            release_pool_block(context->block24);
        if (context->block28)
            release_pool_block(context->block28);
        if (context->block2C)
            release_pool_block(context->block2C);
        if (context->block30)
            release_pool_block(context->block30);
    }
}
