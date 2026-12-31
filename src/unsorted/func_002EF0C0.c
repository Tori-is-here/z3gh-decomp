#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Movie {
    s32 slot;
    s16 next;
    s16 current;
} Movie;

typedef struct Task {
    u8 unknown_00[0x30];
    Movie movie;
} Task;

extern s32 query_sofdec_playback_state(s32);
extern void set_sofdec_playback_frame_parameters(s32, s32, s32, s32);
extern void destroy_sofdec_playback_slot(s32);
extern void func_002EF230();

static inline void stop(Task *task, Movie *movie)
{
    if (movie->slot >= 0)
        destroy_sofdec_playback_slot(movie->slot);
    movie->slot = -1;
    set_task_callback(task, func_002EF230);
}

void func_002EF0C0(Task *task)
{
    Movie *movie = &task->movie;
    s32 frames[13] = {3971, 3977, 3976, 3982, 3980, 3979, 3974, 3978, 3973, 3975, 3972, 3970, 3981};

    if (movie->slot < 0)
        return;
    switch (query_sofdec_playback_state(movie->slot)) {
    case 0:
        if (movie->next >= 0)
            set_sofdec_playback_frame_parameters(movie->slot, frames[movie->next], -1, -1);
        movie->current = movie->next;
        break;
    case 1:
        break;
    case 2:
    case 3:
        if (movie->next < 0 || movie->next != movie->current)
            stop(task, movie);
        break;
    case -1:
    case 4:
        stop(task, movie);
        break;
    }
}
