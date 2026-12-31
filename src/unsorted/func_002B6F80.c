#include "m2c_prelude.h"

typedef struct Work {
    u8 unknown_00[0x50];
    s32 value;
} Work;

typedef struct Request {
    u8 unknown_00[4];
    s16 state;
    u8 unknown_06[0x3A];
    Work *work;
} Request;

typedef struct Owner {
    s32 *index;
    u8 unknown_04[0xC];
    s32 callback;
    u8 unknown_14[4];
    Request *first;
    Request *second;
} Owner;

typedef struct Entry {
    Work *work;
    s32 unknown_04;
    s32 value;
    u8 unknown_0C[0x1C];
} Entry;

typedef struct Info {
    s32 path;
    s32 group;
} Info;

typedef struct Context {
    s32 group;
    u8 unknown_04[0x1C];
    char *paths;
    u8 unknown_24[8];
    Info *info;
} Context;

extern Entry D_005713F0[][4];
extern Request *queue_file_read_path(const char *, s32, s32);
extern void release_file_work_reference(Work *);
extern void release_file_request(Request *, s32);
extern s32 func_002B6E90(Owner *, Context *);

static inline s32 take_file(Owner *owner, Context *context)
{
    s32 *index = owner->index;
    s32 group = context->info->group;
    Request *request = owner->second;
    Work *work;
    Entry *entry;
    s32 value;

    if (request->state != 3)
        return 3;
    owner->callback = 0;
    work = request->work;
    value = work->value;
    entry = &D_005713F0[*index][group];
    if (entry->work) {
        release_file_work_reference(entry->work);
        entry->work = 0;
    }
    entry->work = work;
    entry->value = value;
    request->work = 0;
    release_file_request(request, 0);
    if (owner->first)
        release_file_request(owner->first, 0);
    owner->first = 0;
    owner->second = 0;
    return 1;
}

s32 func_002B6F80(Owner *owner, Context *context)
{
    Info *info = context->info;
    char *paths = context->paths;

    context->group = info->group;
    owner->first = 0;
    owner->second = queue_file_read_path(paths + info->path, 0, 1);
    owner->callback = (s32)func_002B6E90;
    return take_file(owner, context);
}
