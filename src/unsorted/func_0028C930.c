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
    u8 unknown_008[0x10];
    void *name;
    u8 unknown_01C[0xC];
    void *picture;
    u8 unknown_02C[0x10];
    void *arrow;
    void *speaker;
    u8 unknown_044[4];
    Entry entries[40];
    u8 unknown_228[8];
    Task *signal;
    u8 unknown_234[8];
    u16 pads;
    u16 previous_language;
    u16 language;
    s16 numbers[13];
    s16 number;
    s16 shown;
    u8 cursor;
    u8 count;
    s8 state;
    s8 unknown_263;
    s8 mode;
    u8 unknown_265;
    s8 speech;
    s8 voice;
    s8 line;
    u8 unknown_269[3];
    s32 angle;
    s32 target;
    s32 turn;
    s32 turn_speed;
    f32 delay;
    f32 wait;
    u8 unknown_284[4];
    s32 route;
    f32 time;
} Stage;

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_004960D0[];
extern void set_resource_translation_context(u8 *, s32);
extern void collect_render_node_graph(void *, s32);
extern u32 advance_pseudorandom_state(s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

extern u16 D_0058664E[], D_00586652[], D_005866B2[], D_00586706[], D_0058670A[], D_0058676A[];
extern s8 D_0046A5C9[], D_0046A5CE[];
extern const s16 D_0040C390[][2];
extern u8 D_00422E10[][2];
extern void *acquire_render_record_node(void *, f32);
extern void func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_0028A030(Stage *);
extern void func_0028B5D0(Stage *);
extern void func_0028B880(Stage *);
extern void func_0028BD20(Stage *);
extern void func_0028BED0(Stage *);
extern void func_0028C410(Stage *, u16);
extern void func_0028C6E0(Task *);
extern void func_0028C740(Task *);
extern void func_0028C780(Task *);
extern void func_002BD7D0(u64, u8);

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
    stage->unknown_263 = 0;
}

static inline void show_number(Stage *stage)
{
    if (stage->shown == stage->number)
        return;
    {
        stage->shown = stage->number;
        use_textures(stage->textures, 0x7000);
        if (stage->name != NULL)
            collect_render_node_graph(stage->name, 1);
        stage->name = acquire_render_record_node(stage->bank->timelines[D_00422E10[stage->number][0]], 0.0f);
        if (stage->picture != NULL)
            collect_render_node_graph(stage->picture, 1);
        stage->picture =
            acquire_render_record_node(stage->bank->timelines[D_00422E10[stage->number][1]], 0.0f);
        if (stage->arrow != NULL)
            collect_render_node_graph(stage->arrow, 1);
        stage->arrow = acquire_render_record_node(stage->bank->timelines[126], 0.0f);
    }
}

static inline void choose(Stage *stage, s32 buttons)
{
    s16 second;

    func_0028BED0(stage);
    stage->state = 4;
    stage->mode = 4;
    D_0046A5C9[0] = stage->number;
    if (stage->number == 12) {
        stage->number = stage->numbers[advance_pseudorandom_state(8) % (stage->count - 1)];
        second = advance_pseudorandom_state(8) >> 2 & 1;
    } else {
        second = 1;
        if (buttons & 0x4000)
            second = 0;
    }
    if (stage->number < 0 || stage->number >= 12)
        stage->number = 0;
    D_0046A5CE[0] = D_0040C390[stage->number][second];
    send_number(stage, -1);
    stage->time = 60.0f;
}

void func_0028C930(Task *task)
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
    if (stage->previous_language != stage->language)
        func_0028C410(stage, stage->language);
    if (stage->pads & 2) {
        pressed |= D_0058664E[0];
        repeated |= D_00586652[0] | D_005866B2[0];
        pads |= 1;
    }
    if (stage->pads & 4) {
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
        set_callback(task, func_0028C740);
    } else if (buttons & 0x1000) {
        play_sound(0, 5);
        func_0028BD20(stage);
        stage->time = 60.0f;
        stage->mode = 5;
        set_callback(task, func_0028C6E0);
    } else if (buttons & 0x8000 && stage->number != 12) {
        play_sound(1, 14);
        for (i = 0; i < stage->count; i++) {
            if (stage->entries[i].number == 12) {
                stage->unknown_263 = 0;
                stage->cursor = i;
                stage->number = 12;
                stage->target = stage->entries[i].angle;
                stage->angle = stage->target;
                stage->turn = 0;
                stage->delay = 0.0f;
                stage->state = 2;
                stage->mode = 2;
                send_number(stage, stage->number);
                show_number(stage);
                break;
            }
        }
    } else if (repeated & 0xA0) {
        play_sound(1, 14);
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
        use_textures(stage->textures, 0x7000);
        if (stage->arrow != NULL)
            collect_render_node_graph(stage->arrow, 1);
        stage->arrow = acquire_render_record_node(stage->bank->timelines[128], 0.0f);
        stage->unknown_263 = 0;
        stage->number = stage->entries[stage->cursor].number;
        stage->target = stage->entries[stage->cursor].angle;
        stage->delay = 12.0f;
        stage->state = 3;
        stage->mode = 3;
        set_callback(task, func_0028C780);
        send_number(stage, -1);
    }
    func_0028A030(stage);
    func_0028B880(stage);
    func_0028B5D0(stage);
}
