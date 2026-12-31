#include "m2c_prelude.h"

typedef struct Task {
    u8 unknown_00[0x1C];
    void (*callback)(struct Task *);
    u8 unknown_20[0x10];
    struct Stage *stage;
    s16 signal;
} Task;

typedef struct Bank {
    u8 unknown_00[0x14];
    void **sources;
    u8 unknown_18[4];
    void **timelines;
} Bank;

typedef struct Entry {
    s32 angle;
    s16 number;
    u8 unknown_06[6];
} Entry;

typedef struct Stage {
    Bank *bank;
    u8 *textures;
    u8 unknown_008[0xC];
    void *title;
    u8 unknown_018[8];
    void *name;
    u8 unknown_024[8];
    s32 unknown_02C;
    u8 unknown_030[4];
    Entry entries[14];
    u8 unknown_0DC[6];
    u8 pads;
    s8 unknown_0E3;
    u16 flags;
    u16 previous_unlocked;
    u16 unlocked;
    s16 numbers[13];
    s16 number;
    u8 cursor;
    u8 count;
    s8 state;
    u8 unknown_109[3];
    s32 angle;
    s32 target;
    s32 turn;
    s32 turn_speed;
    f32 delay;
    f32 time;
    u8 unknown_124[4];
    Task *signal;
} Stage;

typedef struct Save {
    u8 unknown_00[0x90];
    u64 capsules;
    u8 unknown_98[0xC];
    u16 stages;
    u8 unknown_A6[0xD61A];
} Save;

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_004960D0[];
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(void *, s32);
extern u32 advance_pseudorandom_state(s32);
extern u16 D_0058664E[], D_00586652[], D_005866B2[], D_00586706[], D_0058670A[], D_0058676A[];
extern s8 D_0046A5C9[], D_0046A5CE[];
extern const s16 D_0040C390[][2];
extern s16 D_0057E7C4[];
extern const u8 D_00426D60[];
extern s32 D_004283D8[2];
extern Save D_00543C90[];
extern u64 D_0046A5B8[];
extern u32 D_0046A5C0[];
extern void *acquire_render_record_node(void *, f32);
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_002ED910(Stage *);
extern void func_002EE750(Stage *);
extern void func_002EEFD0(Stage *, u16);
extern void func_002EF2C0(Task *);
extern void func_002EF5D0(Task *);
extern void func_002EF7C0(Task *);
extern void *build_render_node_from_source(void *, f32);
extern void func_002BD7D0(u64, u8);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void play_sound(s32 channel, s32 number)
{
    func_00145200(channel, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(channel, 0, number, NULL);
}

static inline void set_callback(Task *task, void (*callback)(Task *))
{
    task->callback = callback == NULL ? NULL : callback;
}

static inline void send_number(Stage *stage, s16 number)
{
    stage->signal->signal = number;
    stage->unknown_0E3 = 0;
}

static inline void show_name(Stage *stage)
{
    use_textures(stage->textures, 0x7000);
    if (stage->name != NULL)
        collect_render_node_graph(stage->name, 0);
    stage->name = acquire_render_record_node(stage->bank->timelines[D_00426D60[stage->number]], 0.0f);
}

static inline void show_title(Stage *stage)
{
    use_textures(stage->textures, 0x7000);
    if (stage->title != NULL)
        collect_render_node_graph(stage->title, 0);
    stage->title = build_render_node_from_source(stage->bank->sources[4], 0.0f);
}

static inline void choose(Stage *stage, s32 buttons)
{
    s16 second;
    s16 number;

    D_0046A5C9[0] = stage->number;
    if (stage->number == 12) {
        stage->number = stage->numbers[advance_pseudorandom_state(8) % (stage->count - 1)];
        second = advance_pseudorandom_state(8) >> 2 & 1;
    } else {
        if (buttons & 0x4000)
            second = 0;
        else
            second = 1;
    }
    if (stage->number < 0 || stage->number >= 12)
        stage->number = 0;
    number = D_0040C390[stage->number][second];
    D_0046A5CE[0] = number;
    D_0057E7C4[0] = number;
    stage->state = 4;
    stage->time = 35.0f;
    show_title(stage);
    send_number(stage, -1);
}

static inline void collect_unlocked(Stage *stage)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if ((D_004283D8[i] & 0x7FFF) == 4) {
            D_0046A5C0[0] |= D_00543C90[i].stages;
            D_0046A5B8[0] |= D_00543C90[i].capsules;
        }
    }
    stage->unlocked |= *(u16 *)D_0046A5C0;
}

/* Lets the players turn the wheel of stages, pick one or go back. */
void func_002EF8D0(Task *task)
{
    Stage *stage;
    u16 repeated;
    u16 pressed;
    s32 i;
    s32 buttons;
    u8 pads;

    stage = task->stage;
    pressed = 0;
    pads = 0;
    repeated = 0;
    func_002EE750(stage);
    if (stage->flags & 0x80) {
        collect_unlocked(stage);
        {
            u16 unlocked = stage->unlocked;

            if (stage->previous_unlocked != unlocked)
                func_002EEFD0(stage, unlocked);
        }
    }
    if (stage->pads & 1) {
        pressed |= D_0058664E[0];
        repeated |= D_00586652[0] | D_005866B2[0];
        pads |= 1;
    }
    if (stage->pads & 2) {
        pressed |= D_00586706[0];
        repeated |= D_0058670A[0] | D_0058676A[0];
        pads |= 2;
    }
    if (pressed & 1) {
        func_002BD7D0(0x0082004001000000, pads);
        repeated = 0;
        pressed = 0;
    }
    buttons = pressed;
    if (buttons & 0x6000) {
        play_sound(0, 3);
        choose(stage, buttons);
        set_callback(task, func_002EF5D0);
    } else if (buttons & 0x1000) {
        play_sound(0, 5);
        send_number(stage, -1);
        stage->time = 60.0f;
        stage->unknown_02C = 0;
        func_002ED910(stage);
        set_callback(task, func_002EF2C0);
    } else if (buttons & 0x8000 && stage->number != 12) {
        play_sound(1, 11);
        for (i = 0; i < stage->count; i++) {
            if (stage->entries[i].number == 12) {
                stage->cursor = i;
                stage->number = 12;
                stage->target = stage->entries[i].angle;
                stage->angle = stage->target;
                stage->turn = 0;
                stage->delay = 0.0f;
                stage->state = 2;
                send_number(stage, stage->number);
                show_name(stage);
                break;
            }
        }
    } else if (repeated & 0xA0) {
        play_sound(1, 11);
        if (repeated & 0x20) {
            if (stage->cursor < stage->count - 1)
                stage->cursor++;
            else
                stage->cursor = 0;
            stage->turn = stage->turn_speed;
        } else if (repeated & 0x80) {
            if (stage->cursor > 0)
                stage->cursor--;
            else
                stage->cursor = stage->count - 1;
            stage->turn = -stage->turn_speed;
        }
        stage->number = stage->entries[stage->cursor].number;
        stage->target = stage->entries[stage->cursor].angle;
        stage->delay = 12.0f;
        stage->state = 3;
        set_callback(task, func_002EF7C0);
        send_number(stage, -1);
    }
}
