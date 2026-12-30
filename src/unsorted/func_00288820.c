#include "m2c_prelude.h"
#include <stddef.h>

typedef struct tcb_record MenuTask;
typedef struct {
    u8 pad0[0x1C];
    void **animation;
} MenuResource;
typedef struct {
    s32 animation;
    s32 pad04;
    s32 frame;
    s32 hidden;
    u8 pad10[0x20];
} MenuTrack;
typedef struct {
    u8 pad0[0x30];
    MenuResource *resource;
    u8 pad34[0x14];
    s32 state;
    u8 pad4C[0xC];
    s32 page, changed;
    s16 mode, sound_flags;
    MenuTrack main_track, page_track, extra_track;
} MenuState;

extern MenuState *g_mode_reset_word_004283C0;
extern f32 D_0042803C, D_004960D0[];
extern u16 D_0058664E[], D_00586706[];
extern void func_002891A0(void);
extern void func_00288330(void);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 query_render_animation_mask(void *, f32);
extern void func_002BD7D0(s64, s32);

static inline void play_menu_cue(s32 cue)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, cue, 0);
}

void func_00288820(MenuTask *task)
{
    s32 *state = &g_mode_reset_word_004283C0->state;
    s32 current = *state;
    MenuTrack *main_track;
    MenuTrack *page_track;
    MenuResource *resource;
    u32 buttons;
    if (current <= 1)
        return;
    if (current == 2) {
        *state = 3;
        return;
    }
    if (current == 6) {
        *state = 7;
        return;
    }
    if (current == 8) {
        func_002891A0();
        return;
    }
    if (!(g_mode_reset_word_004283C0->sound_flags & 1)) {
        play_menu_cue(0x15);
        g_mode_reset_word_004283C0->sound_flags |= 1;
    }
    func_00288330();
    g_mode_reset_word_004283C0->main_track.frame = g_mode_reset_word_004283C0->main_track.frame + 1u;
    g_mode_reset_word_004283C0->page_track.frame = g_mode_reset_word_004283C0->page_track.frame + 1u;
    g_mode_reset_word_004283C0->extra_track.frame = g_mode_reset_word_004283C0->extra_track.frame + 1u;
    {
        s32 phase = g_mode_reset_word_004283C0->state;
        main_track = &g_mode_reset_word_004283C0->main_track;
        resource = g_mode_reset_word_004283C0->resource;
        page_track = &g_mode_reset_word_004283C0->page_track;
        if (phase == 7) {
            main_track->animation = (g_mode_reset_word_004283C0->page != 0) ? (3) : (4);
            if (query_render_animation_mask(resource->animation[main_track->animation],
                                            main_track->frame * D_0042803C) == 0xFF)
                g_mode_reset_word_004283C0->state = 8;
            return;
        }
        if (phase == 3) {
            main_track->animation = 2;
            if (query_render_animation_mask(resource->animation[main_track->animation],
                                            main_track->frame * D_0042803C) == 0xFF) {
                g_mode_reset_word_004283C0->state = 5;
                main_track->animation = 6;
                main_track->frame = 1000;
            }
            return;
        }
        if (phase == 4) {
            if (query_render_animation_mask(resource->animation[main_track->animation],
                                            main_track->frame * D_0042803C) == 0xFF) {
                s32 *changed = &g_mode_reset_word_004283C0->changed;
                if (*changed != 0) {
                    g_mode_reset_word_004283C0->state = 5;
                    g_mode_reset_word_004283C0->page ^= 1;
                    g_mode_reset_word_004283C0->changed = 0;
                } else {
                    *changed = 1;
                    main_track->animation = 6;
                    main_track->frame = 0;
                    if (g_mode_reset_word_004283C0->page != 0) {
                        page_track->hidden = 0;
                        page_track->animation = 14;
                        page_track->frame = 0;
                    } else {
                        page_track->hidden = 1;
                    }
                }
            }
            return;
        }
        buttons = D_0058664E[0] | D_00586706[0];
        if (buttons & 1) {
            func_002BD7D0(((s64)0x00108000) << 32, 3);
            return;
        }
        if (buttons & 0x1000 || buttons & 0x4000) {
            play_menu_cue(5);
            g_mode_reset_word_004283C0->state = 7;
            main_track->frame = 0;
            page_track->frame = 0;
            main_track->animation = 3;
            page_track->animation = 12;
            g_mode_reset_word_004283C0->extra_track.frame = 0;
            return;
        }
        if (!(buttons & 0x80) && !(buttons & 0x20) && !(buttons & 0x8000)) {
            return;
        }
        play_menu_cue(0x12);
        g_mode_reset_word_004283C0->state = 4;
        g_mode_reset_word_004283C0->main_track.frame = 0;
        g_mode_reset_word_004283C0->page_track.frame = 0;
        main_track->animation = 5;
        if (g_mode_reset_word_004283C0->page == 0) {
            page_track->animation = 13;
            page_track->frame = 0;
        }
    }
}
