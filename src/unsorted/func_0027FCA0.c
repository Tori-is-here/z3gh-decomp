#include "m2c_prelude.h"
#pragma inline_depth(6)

typedef struct Source {
    u8 unknown_00[0x1C];
    void **timelines;
} Source;

typedef struct Screen {
    u8 unknown_00[8];
    Source *source;
    u8 *textures;
} Screen;

typedef struct Roster {
    u8 unknown_000[0x44];
    s16 skills[38][7];
    s8 levels[38][12];
    u8 costumes[0x780];
    s8 cursor;
} Roster;

typedef struct Work {
    s8 state;
    s8 loaded;
    s8 result;
    s8 is_random;
    s8 character;
    s8 costume;
    u8 flags;
    u8 second_player;
    u8 is_human;
    u8 count;
    u8 stage;
    u8 unknown_0B;
    u8 option;
    u8 choice;
    u8 unknown_0E[2];
    s64 shown;
    u8 unknown_18[0x10];
    void *ring;
    void *model;
    void *voice;
    void *request;
    u8 unknown_38[0x14];
    void *portrait;
    u8 unknown_50[0x1C];
    s8 levels[12];
    Roster *roster;
} Work;

typedef struct Selection {
    s32 unknown_00;
    s16 characters[2];
    s16 portraits[2];
    s8 costumes[2];
    u8 unknown_0E[2];
    s8 pending[2];
    u8 options[2];
    u8 choices[2];
} Selection;

typedef struct Details {
    s8 unknown_00;
    s8 character;
    s8 unknown_02;
    s8 levels[8];
    s16 skills[7];
    u8 unknown_1A[0x10];
} Details;

extern Screen *g_mode_reset_word_004283B0;
extern Selection D_00543C20;
extern s8 D_00543C40[];
extern s16 D_00422B30[];
extern s16 D_0057E7F0[];
extern s8 D_0046A5CC[], D_0046A5CF[], D_0046A5D1[];
extern u16 D_0058664C[], D_00586704[], D_0058664E[], D_00586706[];
extern u16 D_00586652[], D_005866B2[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[];
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void func_00145200(s32, s32, f32);
extern void func_00145040(s32, s32, s32, s32);
extern s8 func_00304340(void *);
extern void func_00304350(void *, s16, s32);
extern s8 func_002822F0(s16, s16);
extern void func_00286350(void *, s16);
extern void func_002BEA30(void *, s16, s16);
extern void func_002F2CE0(Roster *, u8, s8);
extern void func_00300440(Details *, s32);
extern void collect_render_node_graph(void *, s32);
extern void *acquire_render_record_node(void *, f32);
extern u32 advance_pseudorandom_state(s32);
extern void *memcpy(void *, const void *, u32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void play_sound(s32 channel, s32 sound)
{
    func_00145200(channel, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(channel, 0, sound, 0);
}

static inline u16 get_pressed(s32 flags)
{
    u16 value = flags & 2 ? D_0058664E[0] : 0;

    value |= (u16)(flags & 4 ? D_00586706[0] : 0);
    return value;
}

static inline u16 get_repeated(s32 flags)
{
    u16 value = flags & 2 ? D_00586652[0] | D_005866B2[0] : 0;

    value |= (u16)(flags & 4 ? D_0058670A[0] | D_0058676A[0] : 0);
    return value;
}

static inline u16 get_held(s32 flags)
{
    u16 value = flags & 2 ? D_0058664C[0] : 0;

    value |= (u16)(flags & 4 ? D_00586704[0] : 0);
    return value;
}

static inline void store_selection(Work *work)
{
    Selection *selection = &D_00543C20;
    s16 player = work->second_player;

    D_00543C20.characters[player] = work->character;
    selection->portraits[player] = work->is_random ? 38 : work->character;
    selection->costumes[player] = work->costume;
    selection->options[player] = work->option;
    selection->choices[player] = work->choice;
}

static inline void change_costume(Work *work, s32 change)
{
    s8 costume = func_002822F0(work->second_player, change);

    work->costume = costume;
    work->roster->costumes[work->character] = costume;
}

static inline void choose_character(Work *work)
{
    Roster *roster = work->roster;

    work->character = roster->cursor;
    work->costume = roster->costumes[work->character];
    store_selection(work);
    change_costume(work, 0);
}

static inline void show_voice(Work *work)
{
    if (work->voice)
        func_002BEA30(work->voice, D_00422B30[work->character], work->costume);
}

static inline void show_model(Work *work)
{
    if (work->model)
        func_00286350(work->model, work->character);
}

static inline void *acquire_timeline(Source *source, s32 number)
{
    return acquire_render_record_node(source->timelines[number], 0.0f);
}

static inline void show_portrait(Work *work, Screen *screen)
{
    use_textures(screen->textures, 0x3000);
    if (work->portrait)
        collect_render_node_graph(work->portrait, 1);
    work->portrait = acquire_timeline(screen->source, work->character + 105);
}

static inline void copy_levels(Work *work)
{
    if (work->stage == 7 || work->stage == 5 || work->stage == 1)
        memcpy(work->levels, work->roster->levels[work->character], 12);
}

static inline void show_details(Work *work)
{
    Details details;
    Roster *roster = work->roster;
    s8 *levels = roster->levels[work->character];
    s32 i;

    details.character = work->character;
    details.unknown_02 = 0;
    details.levels[0] = levels[0];
    details.levels[1] = levels[1];
    details.levels[2] = levels[2];
    details.levels[3] = levels[3];
    details.levels[4] = levels[4];
    details.levels[5] = levels[5];
    details.levels[6] = levels[6];
    details.levels[7] = levels[7];
    for (i = 0; i < 7; i++)
        details.skills[i] = roster->skills[work->character][i];
    func_00300440(&details, 0x5000);
}

static inline void choose_random(Work *work, Screen *screen)
{
    s16 choices[38];
    s16 count = 0;
    s64 shown = work->shown;
    s32 i;

    for (i = 0; i < 38; i++) {
        if (shown & (1LL << i))
            choices[count++] = i;
    }
    work->is_random = 1;
    work->character = choices[advance_pseudorandom_state(8) % count];
    work->costume = work->stage != 3 ? advance_pseudorandom_state(8) % D_00543C40[work->character] : 0;
    if (work->character == 0 && work->costume == 3)
        work->costume = 4;
    store_selection(work);
    change_costume(work, 0);
    show_portrait(work, screen);
    show_model(work);
    show_voice(work);
}

static inline void confirm(Work *work, Screen *screen)
{
    play_sound(0, 3);
    work->state = 5;
    choose_character(work);
    if (work->stage != 1) {
        s32 player = work->second_player;

        s32 id = D_00422B30[work->character];

        work->is_random = 0;
        if (id == -1)
            choose_random(work, screen);
        else
            store_selection(work);
        D_0046A5CF[player] = D_00422B30[work->character];
        D_0046A5D1[player] = work->costume;
    } else {
        D_0057E7F0[0] = work->character;
    }
    copy_levels(work);
}

/* Handles the buttons of one player on the character selection: turns the ring, changes the costume, opens
 * the details, picks a random character or confirms the choice. */
void func_0027FCA0(Work *work)
{
    Selection *selection = &D_00543C20;
    Screen *screen = g_mode_reset_word_004283B0;
    u16 pressed;
    u16 repeated;
    u16 held;

    if (func_00304340(work->ring) == 2)
        return;
    if (!(work->flags & 8)) {
        pressed = get_pressed(work->flags);
        repeated = get_repeated(work->flags);
        held = get_held(work->flags);
    } else {
        pressed = 0;
        repeated = 0;
        held = 0;
    }
    if (selection->pending[work->second_player] != -1) {
        work->costume = selection->pending[work->second_player];
        selection->pending[work->second_player] = -1;
        store_selection(work);
        change_costume(work, 0);
        show_voice(work);
    }
    if (work->stage == 5 && (D_0046A5CC[0] == 1 || D_0046A5CC[0] == 2) && (pressed & 8)) {
        show_details(work);
        work->state = 6;
        return;
    }
    if (pressed & 0x4000) {
        s32 side;

        confirm(work, screen);
        side = (s8)(s32)(work->second_player ? (void *)1 : NULL);
        switch (work->stage) {
        case 1:
        case 7:
            return;
        case 5:
            func_002F2CE0(work->roster, side, work->is_human == 0 ? -1 : side != 0);
            return;
        default:
            return;
        }
    }
    if ((pressed & 0x8000) && work->character != 38 && (work->shown & (1LL << 38))) {
        play_sound(1, 11);
        func_00304350(work->ring, 5, -1);
        choose_character(work);
        show_model(work);
        show_voice(work);
        show_portrait(work, screen);
        return;
    }
    if (repeated & 0x50) {
        s32 is_fast = (held & 0xC00) != 0;

        play_sound(1, 11);
        if (repeated & 0x40)
            func_00304350(work->ring, is_fast ? 3 : 1, -1);
        else if (repeated & 0x10)
            func_00304350(work->ring, is_fast ? 4 : 2, -1);
        choose_character(work);
        copy_levels(work);
        show_model(work);
        show_voice(work);
        show_portrait(work, screen);
        return;
    }
    if (repeated & 0xA0) {
        s32 change;
        s16 costume;

        if (work->stage == 7 || work->stage == 3 || work->stage == 1)
            return;
        change = 0;
        if (repeated & 0x80)
            change--;
        else if (repeated & 0x20)
            change++;
        costume = work->costume;
        change_costume(work, change);
        if (costume != work->costume) {
            play_sound(0, 2);
            show_voice(work);
        }
        return;
    }
}
