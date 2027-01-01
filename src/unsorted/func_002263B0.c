#include "m2c_prelude.h"

typedef struct Cards {
    s32 items[16];
    u16 usable;
    u8 unknown_42[0xE];
} Cards;

typedef struct Decks {
    u8 unknown_00[0xC];
    Cards *entries;
} Decks;

typedef struct Panel {
    u8 unknown_00[0xA];
    s16 cursor;
    u8 unknown_0C[4];
    s16 direction;
    s32 top;
    s32 count;
    f32 time;
    u8 unknown_20[4];
    f32 move_time;
} Panel;

typedef struct Profile {
    u8 unknown_00[0x1C];
    s32 selected;
} Profile;

typedef struct Runtime {
    u8 unknown_0000[0x10C0];
    s16 player;
    s16 profile;
    u8 unknown_10C4[0x88];
    s32 characters[2];
} Runtime;

typedef struct Browser {
    s8 move, page, is_accepted, is_cancelled;
    s8 unknown_04[3];
    s8 is_swapped;
    s8 buttons;
    u8 unknown_09[0x13];
    f32 previous_offset, offset;
    s32 is_searching;
    Decks *decks;
    s32 selected, deck_count, slot;
    u8 unknown_38[4];
    s32 saved_top, saved_count;
} Browser;

typedef struct Status {
    u8 unknown_00[0x34];
    s16 kind;
    u8 unknown_36[0xA];
} Status;

typedef struct Render {
    u8 unknown_000[0x7E2];
    s16 mode;
} Render;

extern Render *g_render_data_base;
extern Runtime *D_00427A04;
extern f32 D_00428304;
extern f32 D_004960D0[];
extern Browser D_00541870;
extern s32 find_character_animation_scale_key_index(s32);
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern Profile *func_0021EC40(s32);
extern u8 *func_0021EC70(s32);
extern s32 func_001C87B0(s32, s32);
extern s32 func_00225EA0(Panel *);
extern void func_00243690(Status *, s32, s32, s32);

static inline void play_sound(s32 number)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, number, NULL);
}

static inline s16 get_player(Runtime *runtime)
{
    if (runtime->profile != -1)
        return runtime->profile;
    return runtime->player;
}

static inline void update_time(Panel *panel)
{
    panel->time += D_00428304;
    if (panel->direction & 3) {
        panel->move_time += D_00428304;
        if (panel->move_time > 8.0f)
            panel->direction = 0;
    }
}

static inline void start_move(Panel *panel, s32 is_forward)
{
    if (is_forward)
        panel->direction = 1;
    else
        panel->direction = 2;
    panel->move_time = 0.0f;
    D_00541870.previous_offset = D_00541870.offset;
}

static inline s32 get_mode(void)
{
    return g_render_data_base ? g_render_data_base->mode : -1;
}

/* Runs the capsule deck list: switches between the two lists, scrolls, and returns the chosen row, -1 for
 * cancel or -3 for nothing yet. */
s32 func_002263B0(Panel *panel)
{
    Profile *profile;
    Runtime *runtime;
    s32 id;
    s32 count;
    s32 player;
    s32 index;
    runtime = D_00427A04;
    if (D_00541870.is_swapped & 1) {
        panel->direction = 0;
        if (D_00541870.is_searching == 0) {
            D_00541870.is_searching = 1;
            D_00541870.saved_top = panel->top;
            D_00541870.slot = 0;
            D_00541870.saved_count = panel->count;
            panel->cursor = 0;
            panel->top = D_00541870.selected;
            panel->count = D_00541870.deck_count;
        } else {
            D_00541870.is_searching = 0;
            D_00541870.selected = panel->top + panel->cursor;
            D_00541870.deck_count = panel->count;
            panel->cursor = 0;
            panel->top = D_00541870.saved_top;
            panel->count = D_00541870.saved_count;
        }
    }

    if (D_00541870.is_searching == 1)
        return func_00225EA0(panel);
    id = get_player(runtime);
    player = id;
    find_character_animation_scale_key_index(player);
    func_0021EC70(player);
    profile = func_0021EC40(player);
    index = panel->top + panel->cursor;
    count = panel->count;
    D_00541870.saved_top = panel->top;
    D_00541870.saved_count = count;
    if (index >= count)
        index -= count;
    update_time(panel);
    if (count <= 0) {
        if (D_00541870.is_cancelled || D_00541870.is_accepted)
            return -1;
        return -3;
    }
    if (D_00541870.is_accepted) {
        if (count >= 7) {
            Status status;
            s32 result;

            func_00243690(&status, player, runtime->characters[player], index);
            result = func_001C87B0(runtime->profile, status.kind);
            if (get_mode() != 3 || result == 2) {
                profile->selected = index;
                return profile->selected;
            }
            play_sound(6);
            return -3;
        }
        return panel->cursor;
    }
    if (D_00541870.is_cancelled) {
        if (count >= 7)
            profile->selected = index;
        return -1;
    }
    if (D_00541870.move) {
        panel->cursor -= D_00541870.move;
        start_move(panel, D_00541870.move > 0);
        if (count >= 7) {
            if (panel->cursor < 0) {
                panel->cursor = 0;
                panel->top--;
                if (panel->top < 0)
                    panel->top = count - 1;
            }
            if (panel->cursor >= 6) {
                panel->cursor = 5;
                panel->top++;
                if (panel->top >= count)
                    panel->top = 0;
            }
        } else {
            if (panel->cursor >= count)
                panel->cursor = 0;
            if (panel->cursor < 0)
                panel->cursor = count - 1;
        }
        play_sound(2);
    }
    if (D_00541870.page) {
        start_move(panel, D_00541870.page <= 0);
        if (count >= 7) {
            panel->top += D_00541870.page * 6;
            while (panel->top >= count)
                panel->top -= count;
            while (panel->top < 0)
                panel->top += count;
        } else if (D_00541870.page < 0) {
            panel->cursor = 0;
        } else {
            panel->cursor = count - 1;
        }
        play_sound(2);
    }
    return -3;
}
