#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Card {
    s32 unknown_00;
    s32 angle;
    s16 face;
    s16 unknown_0A;
} Card;

typedef struct Movie {
    u8 unknown_00[0x30];
    s32 slot;
} Movie;

typedef struct Files {
    u8 unknown_000[0x44];
    Card cards[41];
    Movie *movie;
    u8 unknown_234[0x2C];
    u8 index;
    u8 unknown_261;
    u8 state;
} Files;

typedef struct Position {
    f32 x, y, z, w;
} Position;

extern u8 g_mode_vu_render_state_context_003A7000[];
extern s32 query_sofdec_playback_state(s32);
extern s32 func_00143F40(s32);
extern void prepare_dual_context_records(s32);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void compose_vu_translation_from_three_axes(f32, f32, f32);
extern void func_0013BFB0(s32);
extern void func_0028AFF0(Files *, s16);
extern void func_0028A520(Files *);

static inline s32 get_movie_state(Movie *movie)
{
    s32 state = 4;

    if (movie->slot >= 0)
        state = query_sofdec_playback_state(movie->slot);
    return state;
}

static inline void draw(Files *files, Card *card)
{
    Position position;

    push_vu_register_state(g_mode_vu_render_state_context_003A7000);
    compose_vu_translation_from_three_axes(0.0f, 460.0f, -4000.0f);
    func_0013BFB0(0x1600);
    compose_vu_translation_from_three_axes(0.0f, 0.0f, 1360.0f);
    vu_store_position(&position);
    position.z += 4000.0f;
    position.z *= 2.0f;
    position.z -= 3998.0f;
    vu_load_transform(g_mode_vu_render_state_context_003A7000);
    vu_load_position(&position);
    func_0028AFF0(files, card->face);
    position.z += 1.0f;
    vu_load_transform(g_mode_vu_render_state_context_003A7000);
    vu_load_position(&position);
    func_0028A520(files);
    pop_vu_register_states(1);
}

void func_0028A9B0(Files *files)
{
    if (files->state != 2)
        return;
    if (get_movie_state(files->movie) != 2)
        return;
    if (files->movie->slot < 0)
        return;
    switch (func_00143F40(files->movie->slot)) {
    case -1:
    case 0:
        return;
    }
    prepare_dual_context_records(2);
    draw(files, &files->cards[files->index]);
}
