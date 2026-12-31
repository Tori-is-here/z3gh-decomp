#include "m2c_prelude.h"

typedef struct Source {
    s32 count;
    s32 value;
    s32 slot;
} Source;

typedef struct Command {
    u8 unknown_00[0x2C];
    Source *source;
} Command;

typedef struct Job {
    u8 unknown_00[0x10];
    s32 (*update)(void *);
    u8 unknown_14[0x16];
    s8 slot;
    s8 count;
} Job;

extern s32 func_00262300(void *);
extern void func_002115D0(s32, s32);
extern void func_00211510(s32, f32);
extern s32 func_00211140(s32, s32);

static inline s32 update(Job *job)
{
    if (func_00211140(job->slot, 1) != 0 && job->count > 0) {
        job->count--;
        if (job->count == 0) {
            job->update = 0;
            return 1;
        }
    }
    return 3;
}

/* Script command: starts a motion in a slot and lets it run a number of times. */
s32 func_00262370(Job *job, Command *command)
{
    Source *source = command->source;
    s32 value = source->value;
    s32 count = source->count;
    s32 slot = source->slot;
    job->slot = slot;
    job->count = count;
    job->update = func_00262300;
    func_002115D0(job->slot, value);
    func_00211510(job->slot, 0.0f);
    return update(job);
}
