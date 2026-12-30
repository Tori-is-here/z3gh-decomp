#include "m2c_prelude.h"
#include "vu_inline.h"

extern u8 g_mode_vu_render_state_context_003A7000[];
extern s32 query_sofdec_playback_state(s32);
extern void *func_00143F40(s32);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void compose_vu_translation_from_three_axes(f32, f32, f32);
extern void func_0013BFB0(s32);
extern void func_002ED9B0(void *);
extern void func_002EE440(void *, s32);
extern void prepare_dual_context_records(s32);
typedef struct Movie {
    u8 unknown_00[0x30];
    s32 slot;
} Movie;
typedef struct Work {
    u8 unknown_000[0x108];
    u8 state;
    u8 unknown_109[0x1F];
    Movie *movie;
} Work;
static inline s32 movie_state(Movie *movie)
{
    u32 state = 4;
    if (movie->slot >= 0)
        state = query_sofdec_playback_state(movie->slot);
    return state;
}

void func_002EDE00(Work *work)
{
    f32 position[4];
    void *frame;
    if (work->state == 2) {
        if (movie_state(work->movie) == 2) {
            if (work->movie->slot < 0) {
                return;
            }
            frame = func_00143F40(work->movie->slot);
            if (frame) {
                if ((void *)-1 != frame) {
                    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
                    compose_vu_translation_from_three_axes(0.0f, 460.0f, -4000.0f);
                    func_0013BFB0(0x1600);
                    compose_vu_translation_from_three_axes(0.0f, 0.0f, 1360.0f);
                    vu_store_position(position);
                    position[2] += 4000.0f;
                    position[2] *= 2.0f;
                    position[2] -= 3999.0f;
                    vu_load_transform(g_mode_vu_render_state_context_003A7000);
                    vu_load_position(position);
                    func_002ED9B0(work);
                    prepare_dual_context_records(2);
                    position[2] += 1.0f;
                    vu_load_transform(g_mode_vu_render_state_context_003A7000);
                    vu_load_position(position);
                    func_002EE440(work, 0);
                    pop_vu_register_states(1);
                }
            } else {
                return;
            }
        } else {
            return;
        }
    }
}
