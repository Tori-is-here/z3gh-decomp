#include "m2c_prelude.h"
#include "task_callback.h"
#include "vu_inline.h"

typedef struct Task Task;
typedef struct Node Node;

typedef struct Pad {
    u16 pressed;
    u8 unknown_02[0xB6];
} Pad;

typedef struct Progress {
    u8 unknown_0000[0x11C0];
    f32 position[4];
    s32 place;
    u8 unknown_11D4[0x3C];
} Progress;

typedef struct Save {
    s32 flags[32];
    Progress progress[38];
} Save;

typedef struct Place {
    f32 position[4];
    s32 number;
} Place;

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
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s16 D_004960B4[];
extern f32 D_004960D0[];
extern s8 D_0046A5D6[], D_004C6F10[];
extern u8 D_0046A5B0[], D_00495599[];
extern Pad D_0058664E[];
extern Save D_0049C020;
extern Place D_0055FA60;
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void flush_render_queue_records(void);
extern void func_00134600(f32 *, s32);
extern s32 func_00145040(s32, s32, s32, s32);
extern s32 func_00145200(s32, s32, f32);
extern void func_001F3340(void);
extern void func_001F3460(void);
extern void func_002AE360(void);
extern void func_002AE9E0(Task *);
extern void func_002AEB20(Task *);
extern void func_002AF480(Task *);
extern void func_002ED840(s32, s32, s32);
extern void pop_render_state_record(void);
extern void push_render_state_record(void *);
extern void rebuild_input_state_from_snapshot(u8 *, u8 *);
extern void set_render_runtime_word_00231E00(s32);
extern void set_resource_translation_context(u8 *, s32);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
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

static inline void play_sound(s32 sound)
{
    func_00145200(0, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(0, 0, sound, 0);
}

static inline void set_place(f32 *position, s32 number)
{
    Place *place = &D_0055FA60;

    vu_copy(place->position, position);
    place->number = number;
}

static inline void set_start(s32 index)
{
    Save *save = &D_0049C020;
    Progress *progress = &save->progress[index];

    set_place(progress->position, progress->place);
}

/* Shows the last page of a story chapter until it is confirmed. */
void func_002AEC40(Task *task)
{
    Work *work = D_00428480;

    func_00134600(0, 0);
    set_render_runtime_word_00231E00(D_004960B4[0]);
    use_textures(work->textures, 0x890000);
    draw_node(work->node);
    func_002AE360();
    flush_render_queue_records();
    if (D_0058664E[D_0046A5D6[0]].pressed & 0x4000) {
        play_sound(3);
        work->unknown_98 = 0;
        if (work->finished == 0) {

            func_001F3340();
            rebuild_input_state_from_snapshot(D_0046A5B0, D_00495599);
            set_start(D_004C6F10[0]);
            func_002ED840(8, -1, 0);
            set_task_callback(task, func_002AEB20);
        } else {
            if (work->mode == 0x40000002)
                func_001F3460();
            set_task_callback(task, func_002AE9E0);
        }
        if ((u16)work->mode == 2)
            set_task_callback(D_004284A8, func_002AF480);
    }
}
