#include "m2c_prelude.h"

typedef struct Node Node;
typedef struct Task Task;
typedef void (*TaskCallback)(Task *);

typedef struct Assets {
    u8 unknown_00[0x1C];
    void **timelines;
} Assets;

typedef struct Work {
    Assets *assets;
    void *textures;
    Node *background;
    u8 unknown_0C[0x18];
    Node *title;
    Node *cursor;
    u8 unknown_2C[8];
    Node *left_arrow;
    Node *right_arrow;
    u8 unknown_3C[0x60];
    void *text;
    u8 unknown_A0[0x20];
    u8 selected;
    u8 unknown_C1;
    u8 last;
    u8 message;
    s8 next_mode;
    u8 unknown_C5[0x13];
    f32 delay;
    u8 unknown_DC[4];
    s8 is_leaving;
} Work;

struct Task {
    u8 unknown_00[0x1C];
    TaskCallback callback;
    u8 unknown_20[0x10];
    Work *work;
};

extern void *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern s8 D_0046A5CA[];
extern u16 D_0058664E[], D_00586652[], D_005866B2[], D_00586706[], D_0058670A[], D_0058676A[];
extern f32 D_004960D0[];
extern void func_00134600(f32 *, s32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern void func_00145200(s32, s32, f32);
extern void func_001F3600(s32, s32);
extern void func_001F3620(s32, s32);
extern void func_002BD7D0(u64, u8);
extern void func_002C84A0(void *, s64);
extern void func_002C87D0(Work *, s32);
extern void func_002C89D0(Work *);
extern Node *acquire_render_record_node(void *, f32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_node_graph(Node *, s32);
extern void collect_render_queue_records(Node *);
extern void flush_render_queue_records(void);
extern void set_resource_translation_context(void *, s32);
extern void func_002CB580(Task *);
extern void func_002CB690(Task *);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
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

static inline Node *get_node(Work *work, s32 number)
{
    return acquire_render_record_node(work->assets->timelines[number], 0.0f);
}

void func_002CB740(Task *task)
{
    Work *work = task->work;
    s32 pressed;
    s32 repeated;

    if ((D_0058664E[0] | D_00586706[0]) & 1)
        func_002BD7D0(0x0080004000040000ULL, 3);
    func_002C87D0(work, 0);
    pressed = D_0058664E[0] | D_00586706[0];
    if (pressed & 0x4000) {
        if (work->selected <= work->last) {
            play_sound(3);
            work->delay = 20.0f;
            work->is_leaving = 1;
            work->next_mode = 2;
            use_textures(work->textures, 0x2000);
            if (work->left_arrow != NULL) {
                collect_render_node_graph(work->left_arrow, 1);
                work->left_arrow = acquire_render_record_node(work->assets->timelines[32], 0.0f);
            }
            if (work->right_arrow != NULL) {
                collect_render_node_graph(work->right_arrow, 1);
                work->right_arrow = acquire_render_record_node(work->assets->timelines[33], 0.0f);
            }
            D_0046A5CA[0] = work->selected;
            func_002C84A0(work->text, -1);
            set_callback(task, func_002CB580);
        } else {
            play_sound(6);
        }
    } else if (pressed & 0x1000) {
        play_sound(5);
        func_001F3620(5, 0);
        func_001F3600(10, 0);
        work->next_mode = 3;
        use_textures(work->textures, 0x2000);
        if (work->left_arrow != NULL) {
            collect_render_node_graph(work->left_arrow, 1);
            work->left_arrow = acquire_render_record_node(work->assets->timelines[32], 0.0f);
        }
        if (work->right_arrow != NULL) {
            collect_render_node_graph(work->right_arrow, 1);
            work->right_arrow = acquire_render_record_node(work->assets->timelines[33], 0.0f);
        }
        set_callback(task, func_002CB690);
    } else {
        repeated = (D_00586652[0] | D_005866B2[0]) | (D_0058670A[0] | D_0058676A[0]);
        if (repeated & 0x50) {
            if (repeated & 0x10) {
                if (work->selected > 0) {
                    play_sound(2);
                    work->selected--;
                    use_textures(work->textures, 0x2000);
                    if (work->left_arrow == NULL)
                        work->left_arrow = acquire_render_record_node(work->assets->timelines[28], 0.0f);
                    use_textures(work->textures, 0x2000);
                    if (work->right_arrow == NULL)
                        work->right_arrow = acquire_render_record_node(work->assets->timelines[29], 0.0f);
                    if (work->selected == 0) {
                        use_textures(work->textures, 0x2000);
                        if (work->left_arrow != NULL)
                            collect_render_node_graph(work->left_arrow, 1);
                        work->left_arrow = acquire_render_record_node(work->assets->timelines[34], 0.0f);
                    }
                }
            } else {
                if (work->selected < 2 || work->selected < work->last) {
                    play_sound(2);
                    work->selected++;
                    use_textures(work->textures, 0x2000);
                    if (work->left_arrow == NULL)
                        work->left_arrow = acquire_render_record_node(work->assets->timelines[28], 0.0f);
                    use_textures(work->textures, 0x2000);
                    if (work->right_arrow == NULL)
                        work->right_arrow = acquire_render_record_node(work->assets->timelines[29], 0.0f);
                    if (work->selected >= 2 && work->selected >= work->last) {
                        use_textures(work->textures, 0x2000);
                        if (work->right_arrow != NULL)
                            collect_render_node_graph(work->right_arrow, 1);
                        work->right_arrow = acquire_render_record_node(work->assets->timelines[35], 0.0f);
                    }
                }
            }
            func_002C87D0(work, 1);
            func_002C84A0(work->text, (s16)(work->selected <= work->last ? work->message : 3));
            use_textures(work->textures, 0x2000);
            if (work->title != NULL)
                collect_render_node_graph(work->title, 1);
            work->title = get_node(work, work->selected + 42);
        }
    }
    use_textures(work->textures, 0x2000);
    use_textures(work->textures, 0x2000);
    {
        Node *node = work->background;

        if (node != NULL) {
            advance_render_animation_node(node, 1.0f);
            collect_render_queue_records(node);
        }
    }
    func_002C89D0(work);
    flush_render_queue_records();
    func_00134600(NULL, 0);
}
