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

extern s32 func_00262650(void *);
extern void func_00211640(s32, s32);
extern void func_00211540(s32, f32);
extern s32 func_002112B0(s32, s32);

static inline s32 update(Job *job)
{
    if (func_002112B0(job->slot, 1) != 0 && job->count > 0) {
        job->count--;
        if (job->count == 0) {
            job->update = 0;
            return 1;
        }
    }
    return 3;
}

s32 func_002626C0(Job *job, Command *command)
{
    Source *source = command->source;
    s32 value = source->value;
    s32 count = source->count;
    s32 slot = source->slot;

    /* The self-assignment changes nothing here, but the original's registers
     * only come out with it. */
    count = count;
    job->count = count;
    job->slot = slot;
    job->update = func_00262650;
    func_00211640(job->slot, value);
    func_00211540(job->slot, 0.0f);
    return update(job);
}
