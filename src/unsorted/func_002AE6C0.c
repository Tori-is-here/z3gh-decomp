#include "m2c_prelude.h"
#include "task_callback.h"
typedef struct Task Task;
typedef struct Node Node;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

typedef struct Fighter {
    u8 unknown_0000[0x44];
    s32 resource;
    u8 unknown_0048[0x11C8];
} Fighter;

typedef struct Work {
    u8 unknown_00[0x14];
    s32 mode;
    u8 unknown_18[0x60];
    u8 *textures;
    s32 finished;
    Node *node;
    u8 unknown_84[0x14];
    s32 unknown_98;
} Work;

extern Work *D_00428480;
extern Task *D_004284A8;
extern s32 D_00427CB0;
extern s8 D_00428484;
extern s16 D_004960B4[];
extern s8 D_0046A5D6[], D_004C6F10[];
extern Pad D_0058664E[];
extern u8 D_0049C020[];
extern void func_00134600(f32 *, s32);
extern void set_render_runtime_word_00231E00(s32);
extern void push_render_state_record(void *);
extern void advance_render_animation_node(Node *, f32);
extern void pop_render_state_record(void);
extern void collect_render_queue_records(Node *);
extern void func_002AE360(void);
extern void flush_render_queue_records(void);
extern void begin_fade_increment_with_callbacks(s32, void *, s32);
extern void func_002AF480(Task *);
extern void func_002AE500(Task *);
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

extern f32 D_004960D0[];
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);

static inline void play_sound(s32 route, s32 id)
{
    func_00145200(route, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(route, 0, id, 0);
}

static inline void draw_node(Node *node)
{
    push_render_state_record(0);
    push_render_state_record(0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    collect_render_queue_records(node);
    pop_render_state_record();
}

void func_002AE6C0(Task *task)
{
    Work *work = D_00428480;

    func_00134600(0, 0);
    set_render_runtime_word_00231E00(D_004960B4[0]);
    use_textures(work->textures, 0x890100);
    draw_node(work->node);
    func_002AE360();
    flush_render_queue_records();
    if (D_0058664E[D_0046A5D6[0]].buttons & 0x4000) {
        play_sound(0, 3);
        if (work->finished == 0) {
            if (D_00428484 == 1) {
                D_00427CB0 = ((Fighter *)D_0049C020)[D_004C6F10[0] + 1].resource;
                ((Fighter *)D_0049C020)[D_004C6F10[0] + 1].resource = -1;
            }
            if (work->mode == 0x40000005)
                begin_fade_increment_with_callbacks(10, 0, 0);
        }
        set_task_callback(D_004284A8, func_002AF480);
        D_00428484 = 0;
        work->unknown_98 = 0;
        set_task_callback(task, func_002AE500);
    }
}
