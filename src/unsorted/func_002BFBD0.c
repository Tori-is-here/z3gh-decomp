#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Node Node;

typedef struct Scene {
    u8 unknown_00[0x10];
    u8 *textures;
} Scene;

typedef struct Work {
    Node *nodes[4];
    u8 unknown_10[0x30];
    Node *others[2];
    u8 unknown_48[0x2A];
    u8 level;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work *work;
} Task;

typedef struct Limit {
    u8 value;
    u8 unknown_01[0x27];
} Limit;

extern Scene *g_mode_reset_word_004284D8;
extern s16 D_0040E570[];
extern u8 D_00495599[];
extern Limit D_0049612D[];
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void flush_render_queue_records(void);
extern s32 func_00289170(void);
extern void func_002891A0(void);
extern void func_002ED860(u64, s32);
extern void func_002ED840(s32, s32, s32);
extern void func_002BFA60(Task *);
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);

typedef struct Progress {
    u8 unknown_00[0xA];
    s8 step;
    s8 is_done;
} Progress;

extern Progress D_0046A650;

static inline void use_textures(s32 flags, u8 *textures)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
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

static inline void draw_nodes(Scene *scene, Work *work)
{
    Node *nodes[6] = {0};
    s32 i;

    nodes[0] = work->nodes[0];
    nodes[1] = work->nodes[1];
    nodes[2] = work->nodes[2];
    nodes[3] = work->nodes[3];
    nodes[4] = work->others[0];
    nodes[5] = work->others[1];
    use_textures(0x1000, scene->textures);
    for (i = 0; i < 6; i++)
        draw_node(nodes[i]);
}

/* Draws a training result and raises the level of the character once a button is pressed. */
void func_002BFBD0(Task *task)
{
    Work *work = task->work;

    use_textures(0x1000, g_mode_reset_word_004284D8->textures);
    draw_nodes(g_mode_reset_word_004284D8, work);
    flush_render_queue_records();
    if (func_00289170() != 8)
        return;
    {
        s32 index;

        func_002891A0();
        index = D_0040E570[work->level];
        if (D_00495599[index] < D_0049612D[index].value)
            D_00495599[index]++;
        if (D_0046A650.step < 12) {
            work->level++;
            D_0046A650.step++;
        } else {
            D_0046A650.is_done = 1;
        }
        func_002ED860(0x2000, 0);
        func_002ED840(6, -1, 0);
        set_task_callback(task, func_002BFA60);
    }
}
