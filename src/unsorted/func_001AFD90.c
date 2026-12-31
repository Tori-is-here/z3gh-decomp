#include "m2c_prelude.h"

typedef struct Owner {
    u8 unknown_00[0x1A];
    s16 pad;
} Owner;

typedef struct Actor Actor;

struct Actor {
    u8 unknown_0000[0x1350];
    s32 index;
    u8 unknown_1354[4];
    Actor *substitute;
    u8 unknown_135C[0x48];
    s16 pad;
    u8 unknown_13A6[0x432];
    f32 distance;
    u8 unknown_17DC[0x2F4];
    s16 is_busy;
    u8 unknown_1AD2[0x222];
    Owner *owner;
    u8 unknown_1CF8[0x300];
    s8 effect;
    u8 unknown_1FF9[0x1C];
    s8 is_replaced;
    u8 unknown_2016[0x1A];
};

typedef struct Render {
    u8 unknown_0000[0x7E2];
    s16 mode;
    u8 unknown_07E4[8];
    s32 limit;
    u8 unknown_07F0[0x40];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 count;
    u8 unknown_891C[0x10];
    s32 menu;
    f32 step;
    u8 unknown_8934[0xC];
    s32 winner;
    u8 unknown_8944[4];
    f32 time;
    f32 clock;
    f32 last_clock;
    u8 unknown_8954[8];
    f32 extra_time;
    u8 unknown_8960[0x18D];
    s8 is_stopped;
    u8 unknown_8AEE[4];
    s8 is_counting;
    u8 unknown_8AF3;
    s8 request;
    u8 unknown_8AF5[6];
    s8 is_started;
} Render;

typedef struct Pad {
    s32 is_connected;
    u8 unknown_04[0xA];
    u16 pressed;
    u8 unknown_10[0xA8];
} Pad;

typedef struct Message {
    s32 actor;
    s32 pad;
    s32 value;
} Message;

extern Render *g_render_data_base;
extern s32 (*D_0041F9B0[])(void);
extern void (*D_0041F964[])(void);
extern void (*D_0041F970[])(void);
extern s32 D_0044AF00[];
extern f32 D_0042834C;
extern s32 D_00428164;
extern Pad g_pads[];
extern f32 *func_0021EC20(void);
extern void process_character_animation_selection_events(Actor *);
extern s32 func_002D4850(void);
extern void func_001B2D60(void);
extern void apply_character_animation_distance_delta(Actor *, f32, s32);
extern void func_001AE600(void);
extern void func_0022AA80(s32, Message *);
extern s32 func_00229CD0(void);
extern void func_001AE4B0(s32);

static inline void update_limit(void)
{
    Render *render = g_render_data_base;
    f32 *time = func_0021EC20();
    if (render->limit >= 0)
        *time = render->limit - render->time;
    if (render->is_started == 0)
        render->is_started = 1;
}

static inline void update_clock(void)
{
    g_render_data_base->last_clock = g_render_data_base->clock;
    g_render_data_base->clock += g_render_data_base->step;
    if (g_render_data_base->clock > 100000000.0f) {
        g_render_data_base->last_clock = 0.0f;
        g_render_data_base->clock = g_render_data_base->step;
    }
}

static inline s32 count_players(Render *render, Actor *actors)
{
    s32 i;
    s32 count = 0;
    for (i = 0; i < render->count; i++) {
        if (actors[i].pad != -1)
            count++;
    }
    return count;
}

/* Main step of a round: starts it, runs it and ends it. */
void func_001AFD90(void)
{
    Render *render = g_render_data_base;
    Actor *actors = render->actors;
    s32 actor;
    s32 i;
    s32 result;
    if (render->menu == 0) {
        if (render->is_stopped == 0) {
            render->time += render->step;
            if (0 < render->limit && render->time > render->limit)
                render->time = render->limit;
        }
        if (render->is_counting != 0)
            render->extra_time += render->step;
    }
    update_limit();
    if (D_0041F9B0[render->mode]() != 0) {
        s32 winner = render->winner;
        if (winner >= 0) {
            if (actors[winner].is_replaced != 0)
                winner = actors[winner].substitute->index;
            D_0044AF00[winner]++;
        }
        for (i = 0; i < render->count; i++)
            process_character_animation_selection_events(&actors[i]);
        D_0041F964[0]();
        return;
    }
    update_clock();
    if (D_0042834C > 0.0f)
        return;
    switch (func_002D4850()) {
    case 3:
        func_001B2D60();
        return;
    case 2:
        for (i = 0; i < render->count; i++) {
            if (actors[i].effect == 2)
                actors[i].effect = 0;
        }
    case 0:
        break;
    default:
        if (render->mode == 6)
            return;
        if (render->menu == 0) {
            s32 is_chosen = 0;
            s32 players = count_players(render, actors);
            if (players > 0 && render->mode != 3) {
                if (render->actors[0].is_busy != 0 || render->actors[1].is_busy != 0)
                    return;
            }
            for (i = 0; i < 4; i++) {
                s32 j;
                for (j = 0; j < 2; j++) {
                    s32 k;
                    s32 pad = (j & 1) | ((i & 3) * 2);
                    actor = -1;
                    for (k = 0; k < render->count; k++) {
                        if (actors[k].pad == -2 && pad == actors[k].owner->pad) {
                            actor = k;
                            break;
                        }
                        if (pad == actors[k].pad) {
                            actor = k;
                            break;
                        }
                    }
                    if (actor < 0 && players > 0)
                        continue;
                    if (actor >= 0 && render->mode == 3 && (g_pads[pad].pressed & 1))
                        apply_character_animation_distance_delta(&render->actors[actor],
                                                                 -render->actors[actor].distance, 0x10);
                    if ((g_pads[pad].pressed & 8) || render->request != 0 ||
                        (actor >= 0 && g_pads[pad].is_connected == 0)) {
                        s32 request;
                        is_chosen = 1;
                        request = render->request;
                        if (request != 0) {
                            render->menu = (s8)request;
                        } else {
                            Message message;
                            render->menu = pad + 1;
                            message.actor = actor;
                            message.pad = pad;
                            message.value = 0;
                            func_0022AA80(0, &message);
                        }
                        func_001AE600();
                        render->request = 0;
                        break;
                    }
                }
                if (is_chosen)
                    break;
            }
        } else {
            render->request = 0;
            result = func_00229CD0();
            if (result == -1)
                return;
            func_001AE4B0(result == 0);
            switch (result) {
            case 0:
                render->menu = 0;
                break;
            case 1:
                func_001B2D60();
                break;
            case 2:
                D_00428164 = 4;
                D_0041F970[0]();
                break;
            case 3:
                D_00428164 = 2;
                D_0041F970[0]();
                break;
            }
        }
        return;
    }
}
