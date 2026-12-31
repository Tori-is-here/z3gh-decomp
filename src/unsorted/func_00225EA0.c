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

extern Runtime *D_00427A04;
extern f32 D_00428304;
extern f32 D_004960D0[];
extern Browser D_00541870;
extern s32 find_character_animation_scale_key_index(s32);
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern Profile *func_0021EC40(s32);
extern u8 *func_0021EC70(s32);
extern s32 func_0031EBF0(Decks *, s32, s32);

static inline void play_sound(s32 number)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, number, NULL);
}

static inline s32 get_player(Runtime *runtime)
{
    s16 player;

    if (runtime->profile != -1)
        player = runtime->profile;
    else
        player = runtime->player;
    return player;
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

s32 func_00225EA0(Panel *panel)
{
    s32 player = get_player(D_00427A04);
    s32 result;
    s32 last;
    s32 count;

    find_character_animation_scale_key_index(player);
    func_0021EC70(player);
    func_0021EC40(player);
    result = 0;
    last = D_00541870.deck_count - 7;
    if (panel->top > last) {
        s32 top = panel->top;

        panel->top = last;
        panel->cursor = top - last;
    }
    while (panel->cursor >= 7) {
        if (panel->cursor <= 0)
            break;
        panel->cursor--;
    }
    D_00541870.selected = panel->top + panel->cursor;
    count = panel->count;
    update_time(panel);
    if (count <= 0) {
        if (D_00541870.is_cancelled || D_00541870.is_accepted)
            return -1;
        return -3;
    }
    if (D_00541870.is_accepted)
        return -2;
    if (D_00541870.is_cancelled)
        return -1;
    if (D_00541870.move) {
        s32 first = panel->top;
        s32 row = panel->cursor;

        row -= D_00541870.move;

        if (row < 0) {
            first = panel->top - 1;
            row = 0;
            if (first < 0)
                first = 0;
        }
        if (count >= 8) {
            if (row >= 7) {
                first++;
                row = 6;
                if (first >= count - 7)
                    first = count - 7;
            }
        } else if (row >= count) {
            row = count - 1;
        }
        if (first == panel->top && row == panel->cursor) {
            result = -1;
        } else {
            panel->top = first;
            panel->cursor = row;
            D_00541870.slot = 0;
            result = 1;
            start_move(panel, D_00541870.move > 0);
        }
    }
    if (D_00541870.page) {
        result = 1;
        if (D_00541870.buttons & 4) {
            s32 first = panel->top + D_00541870.page * 7;
            s32 row = panel->cursor;

            if (first < 0) {
                first = 0;
                row = 0;
            }
            if (count > 7) {
                if (first > count - 7) {
                    row += first - (count - 7);
                    first = count - 7;
                    if (row >= 7)
                        row = 6;
                }
            } else {
                first = 0;
                if (D_00541870.page > 0) {
                    row = count - 1;
                    row = row > 6 ? 6 : row;
                } else {
                    row = 0;
                }
            }
            if (first == panel->top && row == panel->cursor) {
                result = -1;
            } else {
                panel->top = first;
                panel->cursor = row;
                D_00541870.slot = 0;
                result = 1;
                start_move(panel, D_00541870.page <= 0);
            }
        } else {
            s32 deck;
            Cards *cards;

            deck = func_0031EBF0(D_00541870.decks, panel->top + panel->cursor, 0);
            cards = &D_00541870.decks->entries[deck];
            D_00541870.slot += D_00541870.page;
            if (D_00541870.slot < 0) {
                D_00541870.slot = 0;
                result = -1;
            }
            if (D_00541870.slot >= 16) {
                D_00541870.slot = 15;
                result = -1;
            }
            if (cards->items[D_00541870.slot] == 0 || (cards->usable & (1 << D_00541870.slot))) {
                if (D_00541870.slot != 0) {
                    D_00541870.slot--;
                    result = -1;
                }
            }
        }
    }
    switch (result) {
    case 1:
        play_sound(2);
        break;
    case -1:
        play_sound(6);
        break;
    }
    return -3;
}
