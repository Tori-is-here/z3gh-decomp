#include "m2c_prelude.h"

typedef struct Node Node;
typedef struct Task Task;
typedef void (*TaskCallback)(Task *);

typedef struct Work {
    Node *background;
    Node *arrows[2];
    u8 unknown_0C[0x20];
    Node *panels[2];
    u8 unknown_34[0x14];
    f32 delay;
    s32 frame;
    s32 line;
    s8 is_spoken;
    u8 unknown_55[3];
    void *text;
    f32 time;
    s32 route;
    u8 phase;
    u8 unknown_65[2];
    u8 mode;
} Work;

struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Work *work;
};

typedef struct Context {
    u8 unknown_00[0x10];
    void *textures;
} Context;

extern Context *g_mode_reset_word_00428388;
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s32 g_pads[], D_005866F8[];
extern u16 D_0058664E[], D_00586652[], D_005866B2[], D_00586706[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[], D_004960D4[];
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_00145200(s32, s32, f32);
extern void func_0026B310(Work *);
extern void func_0026B670(Work *);
extern void func_0026BA40(Work *);
extern void func_0026BC90(Work *);
extern void func_0026C310(Task *);
extern void func_0026C420(Task *);
extern void func_00285860(void);
extern void func_002BD7D0(u64, u8);
extern void func_002C84A0(void *, s16);
extern void advance_render_animation_node(Node *, f32);
extern s32 audio_routes_all_report_state_3(s32);
extern void cleanup_audio_routes(s32);
extern void collect_render_queue_records(Node *);
extern void flush_render_queue_records(void);
extern s32 get_audio_route_state(s32);
extern s32 request_audio_resource_on_route(s32, u32, s32);
extern void set_audio_route_gain(s32, f32);
extern void set_audio_route_state(s32, s32);
extern void set_resource_translation_context(void *, s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(Node *node)
{
    if (node != NULL) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
}

static inline void play_sound(s32 number)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, number, NULL);
}

static inline void set_callback(Task *task, TaskCallback callback)
{
    task->callback = callback == NULL ? NULL : callback;
}

static inline s32 is_repeated(s32 buttons)
{
    return (D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0])) & buttons;
}

static inline void show_choice(Work *work)
{
    func_002C84A0(work->text, work->mode + 1);
    {
        s32 lines[4] = {4544, 4545, 4546, 4547};
        s32 mode = work->mode;

        work->line = mode + 1;
        work->frame = 0;
        work->route = request_audio_resource_on_route(1, lines[mode] | 0x20000, 0);
        set_audio_route_gain(work->route, D_004960D4[0]);
        set_audio_route_state(work->route, 1);
        work->is_spoken = 0;
        work->delay = 5.0f;
    }
    work->phase = work->mode + 1;
}

void func_0026C560(Task *task)
{
    Work *work = task->work;
    s32 i;
    s32 j;
    s32 pressed;

    if ((D_0058664E[0] | D_00586706[0]) & 1)
        func_002BD7D0(0x0080004000040000ULL, 3);
    use_textures(g_mode_reset_word_00428388->textures, 0x1000);
    draw_node(work->background);
    for (i = 0; i < 2; i++)
        draw_node(work->panels[i]);
    func_0026B670(work);
    func_0026B310(work);
    for (j = 0; j < 2; j++)
        draw_node(work->arrows[j]);
    flush_render_queue_records();
    pressed = D_0058664E[0] | D_00586706[0];
    if (pressed & 0x4000) {
        if (work->mode == 0) {
            if (!(D_0058664E[0] & 0x4000)) {
                play_sound(6);
                return;
            }
        } else if (work->mode == 2) {
            if (!(D_00586706[0] & 0x4000)) {
                play_sound(6);
                return;
            }
        } else if (work->mode == 1) {
            if (g_pads[0] != 3 || D_005866F8[0] != 3) {
                play_sound(6);
                return;
            }
        }
        play_sound(3);
        func_0026BC90(work);
        cleanup_audio_routes(work->route);
        func_00285860();
        set_callback(task, func_0026C420);
        return;
    }
    if (pressed & 0x1000) {
        play_sound(5);
        func_0026BA40(work);
        cleanup_audio_routes(work->route);
        func_002C84A0(work->text, -1);
        set_callback(task, func_0026C310);
        return;
    }
    if (is_repeated(0x50)) {
        play_sound(2);
        if (is_repeated(0x10)) {
            if (work->mode != 0)
                work->mode--;
            else
                work->mode = 3;
        } else {
            if (work->mode == 3)
                work->mode = 0;
            else
                work->mode++;
        }
        show_choice(work);
        return;
    }
    if (work->is_spoken == 0) {
        if (audio_routes_all_report_state_3(work->route)) {
            set_audio_route_state(work->route, 0);
            work->is_spoken = 1;
        }
    }
    if (work->phase == 0) {
        if (get_audio_route_state(work->route) == 5)
            show_choice(work);
    }
}
