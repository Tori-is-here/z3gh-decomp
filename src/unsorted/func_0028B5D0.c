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
    u8 state;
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
extern f32 D_0042803C;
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

extern u8 D_00422E30[][3];
extern void *build_render_node_from_source(void *, f32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern s32 func_00230260(void *);
extern void func_0028B460(Stage *);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);

static inline void set_line(Stage *stage, s32 line)
{
    if (stage->speaker != NULL)
        collect_render_node_graph(stage->speaker, 1);
    stage->speaker =
        build_render_node_from_source(stage->bank->sources[D_00422E30[stage->voice][line]], 0.0f);
}

static inline s32 get_sound(u32 number)
{
    s32 sounds[2] = {0x11BB, 0x11BE};

    return sounds[number];
}

void func_0028B5D0(Stage *stage)
{
    switch (stage->speech) {
    case 0:
        return;
    case 1:
        if (stage->state == 2)
            goto waiting;
        if (stage->state == 3) {
        waiting:
            stage->wait -= D_0042803C;
            if (stage->wait <= 0.0f) {
                stage->speech = 2;
                stage->voice = advance_pseudorandom_state(0x20) % 3;
                stage->line = 0;
            }
        }
        return;
    case 2:
        use_textures(stage->textures, 0x7000);
        set_line(stage, 0);
        stage->wait = 0.0f;
        stage->speech = 3;
        stage->route =
            request_audio_resource_on_route(1, get_sound(advance_pseudorandom_state(0x20) & 1) | 0x20000, 0);
        set_audio_route_gain(stage->route, D_004960D0[1]);
        set_audio_route_state(stage->route, 0);
        break;
    case 3:
    case 4:
        func_0028B460(stage);
        break;
    case 5:
    case 6: {
        void *speaker = stage->speaker;

        use_textures(stage->textures, 0x7000);
        if (speaker != NULL) {
            if (func_00230260(speaker) == 0xFF) {
                if (stage->line == 0)
                    set_line(stage, 1);
                if (stage->line >= 2) {
                    stage->speech = 1;
                    return;
                }
            }
            advance_render_animation_node(speaker, 1.0f);
            collect_render_queue_records(speaker);
        }
        return;
    }
    }
    if (stage->state <= 3)
        return;
    if (stage->state == 4)
        stage->speech = 5;
    else
        stage->speech = 6;
}
