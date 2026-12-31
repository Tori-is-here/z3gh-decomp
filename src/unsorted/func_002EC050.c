#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Profile {
    u8 unknown_000[0x44];
    s16 decks[1][7];
    u8 unknown_052[0xB4E];
    s8 deck;
    u8 unknown_BA1[0xF];
    s16 count;
    s16 items[7];
} Profile;

typedef struct Source {
    u8 unknown_00[0x1C];
    void **timelines;
} Source;

typedef struct Assets {
    u8 unknown_00[8];
    Source *source;
    void *textures;
} Assets;

typedef struct Menu {
    u8 unknown_00[0xC];
    s8 is_changed;
    u8 unknown_0D[0x6B];
    Profile *profile;
} Menu;

typedef struct Screen {
    s8 choice;
    s8 unknown_01;
    s8 side;
    s8 pads;
    s8 state;
    u8 unknown_05[3];
    f32 time;
    Menu *menu;
    void *node;
    u8 unknown_14[8];
    void *other_node;
} Screen;

typedef struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Screen *screen;
} Task;

typedef struct Selection {
    s32 count;
    s32 items[9];
} Selection;

extern Assets *g_mode_reset_word_00428520;
extern s16 D_00427DD0, D_00427DD2;
extern s8 D_0046A5CC[], D_0046A5D6[];
extern f32 D_004960D0[];
extern u8 D_00578810[];
extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void *acquire_render_record_node(void *, f32);
extern void collect_render_node_graph(void *, s32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_00272000(Selection *, s32);
extern void func_002BC3E0(s32, Selection *, s32, s32);
extern void func_002BC660(s32, s32, s32, void *);
extern void func_002BD7D0(u64, u8);
extern void func_002EBAA0(Screen *);
extern void func_002EBE50();
extern void func_002EBEB0();
extern void func_002EBF10();
extern void func_002F2CE0(Profile *, u8, s32);
extern void set_resource_translation_context(void *, s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void show_panel(Screen *screen)
{
    Assets *assets = g_mode_reset_word_00428520;
    s16 numbers[2];
    s8 side;

    use_textures(assets->textures, 0x6000);
    numbers[0] = D_00427DD0;
    numbers[1] = D_00427DD2;
    side = screen->side;
    if (screen->node)
        collect_render_node_graph(screen->node, 1);
    screen->node = acquire_render_record_node(assets->source->timelines[numbers[side]], 0.0f);
    if (screen->other_node) {
        collect_render_node_graph(screen->other_node, 1);
        screen->other_node = NULL;
    }
}

static inline void copy_deck(Menu *menu)
{
    u8 count = 0;
    s16 *deck = menu->profile->decks[menu->profile->deck];
    s32 i;

    for (i = 0; i < 7; i++) {
        menu->profile->items[i] = deck[i];
        if (deck[i] != 0)
            count++;
    }
    menu->profile->count = count;
}

static inline s32 get_level(s32 side)
{
    if (D_0046A5CC[0] == 3)
        side = -1;
    else if (D_0046A5CC[0] == 1)
        side = D_0046A5D6[0];
    return side;
}

static inline void select_deck(Menu *menu, s32 slot, s32 deck)
{
    Selection selection;
    s32 i;

    for (i = 0; i < 7; i++)
        selection.items[i] = menu->profile->decks[deck][i];
    selection.count = 7;
    func_00272000(&selection, 0xF0);
    func_002BC3E0(slot, &selection, 0, 0);
}

void func_002EC050(Task *task)
{
    Screen *screen;
    s32 kind;
    u16 repeated;
    u16 pressed;
    u16 used;
    s32 deck;
    s32 slot;
    Menu *menu;

    screen = task->screen;
    menu = screen->menu;
    pressed = 0;
    used = 0;
    repeated = 0;
    if (screen->pads & 1) {
        used |= 1;
        repeated |= D_00586652[0] | D_005866B2[0];
        pressed |= D_0058664E[0];
    }
    if (screen->pads & 2) {
        used |= 2;
        repeated |= D_0058670A[0] | D_0058676A[0];
        pressed |= D_00586706[0];
    }
    if (pressed & 1) {
        func_002BD7D0(0x0080004000040000, used);
        repeated = 0;
        pressed = 0;
    }
    if (pressed & 0x4000) {
        play_sound(3);
        switch (screen->choice) {
        case 0:
            show_panel(screen);
            copy_deck(menu);
            func_002F2CE0(menu->profile, screen->side, get_level(screen->side));
            screen->time = 30.0f;
            screen->state = 3;
            set_task_callback(task, func_002EBEB0);
            break;
        case 1:
            deck = menu->profile->deck;
            switch (D_00578810[0]) {
            case 0:
                slot = 0;
                break;
            case 1:
            case 2:
                slot = screen->side ? 2 : 1;
                break;
            }
            if (screen->pads == 1)
                kind = 0;
            else if (screen->pads == 2)
                kind = 1;
            else
                kind = 2;
            func_002BC660(slot, kind, deck, (u8 *)menu->profile + 0x446);
            select_deck(menu, slot, deck);
            set_task_callback(task, func_002EBF10);
            break;
        }
    } else if (pressed & 0x1000) {
        play_sound(5);
        show_panel(screen);
        screen->time = 30.0f;
        screen->state = 4;
        set_task_callback(task, func_002EBE50);
    } else if (repeated & 0x50) {
        play_sound(2);
        if (screen->choice)
            screen->choice = 0;
        else
            screen->choice = 1;
    }
    menu->is_changed = 1;
    func_002EBAA0(screen);
}
