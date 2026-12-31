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

typedef struct Source {
    s32 path;
    s32 index;
} Source;

typedef struct Command {
    s32 index;
    u8 unknown_04[0x1C];
    s32 directory;
    u8 unknown_24[8];
    Source *source;
} Command;

extern FileRequest *queue_file_read_path(s32, s32, s32);
extern void func_002B0EC0(s32, s32, u8 *, s32);
extern void release_file_request(FileRequest *, s32);
extern void func_002B70A0(void);

static inline s32 finish(Job *job, s32 index)
{
    s32 *group = job->group;
    FileRequest *request = job->first;
    u8 *data;

    if (request->state != 3)
        return 3;
    job->update = 0;
    data = request->data;
    func_002B0EC0(*group, index, data, *(s32 *)(data + 0x50));
    request->data = 0;
    release_file_request(request, 0);
    if (job->second != 0)
        release_file_request(job->second, 0);
    job->second = 0;
    job->first = 0;
    return 1;
}

s32 func_002B7130(Job *job, Command *command)
{
    command->index = command->source->index;
    job->second = 0;
    job->first = queue_file_read_path(command->directory + command->source->path, 0, 1);
    job->update = func_002B70A0;
    return finish(job, command->source->index);
}
