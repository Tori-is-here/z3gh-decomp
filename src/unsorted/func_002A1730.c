#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Position {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Position;

typedef struct Movie {
    s32 width;
    s32 height;
    u8 unknown_08[8];
    u64 texture;
    u8 unknown_18[0xF8];
} Movie;

typedef struct Work {
    u8 unknown_00[0xD0];
    s32 movie;
} Work;

extern Work *g_mode_reset_word_0042846C;
extern s8 D_0046A5D6[];
extern u16 D_0058664E[][0x5C];
extern f32 D_004960CC[];
extern f32 D_004280AC;
extern f32 D_004280B0;
extern Movie D_004360C8[];
extern s32 is_sofdec_playback_inactive_or_complete(s32);
extern s32 query_sofdec_playback_state(s32);
extern void stop_sofdec_playback_slot(s32);
extern void destroy_sofdec_playback_slot(s32);
extern void prepare_dual_context_records(s32);
extern void set_audio_route_gain(s32, f32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern s32 func_00143F40(s32);
extern void func_00137930(s32, void *, s32, u64, u64);
extern void append_vu_render_record(Position *, Position *);
extern void flush_render_packet_batch(void);
extern void func_002A19B0(void *);

static inline void stop_movie(void *task)
{
    stop_sofdec_playback_slot(g_mode_reset_word_0042846C->movie);
    destroy_sofdec_playback_slot(g_mode_reset_word_0042846C->movie);
    g_mode_reset_word_0042846C->movie = -1;
    prepare_dual_context_records(2);
    set_audio_route_gain(0, D_004960CC[0]);
    request_audio_resource_on_route(0, 0x21077, 0);
    set_task_callback(task, func_002A19B0);
}

void func_002A1730(void *task)
{
    s32 buttons = D_0058664E[D_0046A5D6[0]][0];

    if (is_sofdec_playback_inactive_or_complete(g_mode_reset_word_0042846C->movie)) {
        stop_movie(task);
        return;
    }
    if (buttons & 0x1000) {
        stop_movie(task);
        return;
    }
    switch (query_sofdec_playback_state(g_mode_reset_word_0042846C->movie)) {
    case 2:
    case 3: {
        Position position;
        Position coordinate;
        s32 frame;

        frame = func_00143F40(g_mode_reset_word_0042846C->movie);
        if (frame != 0 && frame != -1) {
            func_00137930(0x40000420, 0, -1, 0x44, D_004360C8[g_mode_reset_word_0042846C->movie].texture);
            position.x = 0.0f;
            position.y = 0.0f;
            position.z = 0.0f;
            position.w = 1.0f;
            coordinate.x = 0.0f;
            coordinate.y = 0.0f;
            coordinate.z = 1.0f;
            coordinate.w = 1.0f;
            append_vu_render_record(&position, &coordinate);
            position.x = D_004280AC;
            position.y = D_004280B0;
            coordinate.x = D_004360C8[g_mode_reset_word_0042846C->movie].width;
            coordinate.y = D_004360C8[g_mode_reset_word_0042846C->movie].height;
            append_vu_render_record(&position, &coordinate);
            flush_render_packet_batch();
            return;
        }
    }
    }
}
