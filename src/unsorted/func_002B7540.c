#include "m2c_prelude.h"

typedef struct FileRequest {
    u8 unknown_00[4];
    s16 state;
    u8 unknown_06[0x3A];
    u8 *data;
} FileRequest;

typedef struct Job {
    s32 *group;
    u8 unknown_04[0xC];
    void (*update)(void);
    u8 unknown_14[4];
    FileRequest *second;
    FileRequest *first;
} Job;

typedef struct Slot {
    u8 *file;
    s32 resource;
    s32 unknown_08;
    s32 unknown_0C;
    f32 scale;
    s32 unknown_14;
    u8 unknown_18[8];
    u8 view[0x90];
} Slot;

extern Slot D_00570850[][2];
extern f32 D_004284C0;
extern void release_file_work_reference(u8 *);
extern void dispatch_registered_resource_format(s32);
extern void initialize_view_transform_parameters(u8 *);
extern void release_file_request(FileRequest *, s32);
extern void set_character_resource_file_mode(s32);

static inline void set_file(s32 group, s32 index, u8 *data, s32 resource)
{
    Slot *slot = &D_00570850[group][index];

    if (slot->file != 0)
        release_file_work_reference(slot->file);
    slot->file = data;
    slot->resource = resource;
    dispatch_registered_resource_format(slot->resource);
    initialize_view_transform_parameters(slot->view);
    slot->unknown_08 = 0;
    slot->unknown_0C = 0;
    slot->scale = D_004284C0;
    slot->unknown_14 = 0;
}

s32 func_002B7540(Job *job, s32 *index)
{
    s32 *group = job->group;
    FileRequest *request = job->first;
    u8 *data;

    if (request->state != 3)
        return 3;
    job->update = 0;
    data = request->data;
    set_file(*group, *index, data, *(s32 *)(data + 0x50));
    request->data = 0;
    release_file_request(request, 0);
    if (job->second != 0)
        release_file_request(job->second, 0);
    job->second = 0;
    job->first = 0;
    set_character_resource_file_mode(0);
    return 1;
}
