#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct Node Node;

typedef struct Table {
    u8 unknown_00[4];
    void *source;
} Table;

typedef struct Resource {
    u8 unknown_00[0x14];
    Table *table;
} Resource;

typedef struct Scene {
    u8 unknown_00[0xC];
    Resource *resource;
    u8 *textures;
} Scene;

typedef struct Work {
    Node *background;
    Node *nodes[36];
    u8 unknown_094[4];
    Node *unknown_098;
    Node *unknown_09C;
    u8 unknown_0A0[0x2E];
    u8 name[0x46];
    void *unknown_114;
    void *dialog;
    u8 unknown_11C[0x10];
    u16 items[36];
    u8 count;
} Work;

typedef struct Task {
    u8 unknown_00[0x30];
    Work *work;
} Task;

extern Scene *D_0042854C;
extern void flush_render_queue_records(void);
extern void func_00134600(f32 *, s32);
extern void func_002FB130(Work *);
extern void append_render_queue_record(Node *);
extern s32 func_002FEC70(void *);
extern void func_002FEC40(void *, u8 *);
extern void func_002FEC90(void *);
extern void collect_render_node_graph(Node *, s32);
extern Node *build_render_node_from_source(void *, f32);
extern void func_002C5530(void);
extern void func_002C7D60(void);
extern void *func_002FF8B0(s32);
extern void func_002FB580(Task *);
extern void func_002FB8B0(Task *);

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

static inline void restart(Task *task)
{
    Scene *scene = D_0042854C;
    Work *work = task->work;

    use_textures(scene->textures, 0x5000);
    if (work->background != 0)
        collect_render_node_graph(work->background, 1);
    work->background = build_render_node_from_source(scene->resource->table->source, 0.0f);
    if (work->unknown_098 != 0) {
        collect_render_node_graph(work->unknown_098, 1);
        work->unknown_098 = 0;
    }
    if (work->unknown_09C != 0) {
        collect_render_node_graph(work->unknown_09C, 1);
        work->unknown_09C = 0;
    }
    func_002C5530();
    func_002C7D60();
    set_task_callback(task, func_002FB580);
}

void func_002FB6A0(Task *task)
{
    Scene *scene = D_0042854C;
    Work *work = task->work;
    s32 i;

    flush_render_queue_records();
    func_00134600(0, 0);
    use_textures(scene->textures, 0x5000);
    func_002FB130(work);
    if (work->count <= 4) {
        for (i = 0; i < 36; i++) {
            if (work->items[i] != 0xFFFF)
                append_render_queue_record(work->nodes[i]);
        }
    }
    flush_render_queue_records();
    func_00134600(0, 0);
    switch ((s16)func_002FEC70(work->dialog)) {
    case 6:
        func_002FEC40(work->dialog, work->name);
        restart(task);
        break;
    case 7:
        work->unknown_114 = func_002FF8B0(4);
        set_task_callback(task, func_002FB8B0);
        break;
    default:
        return;
    }
    func_002FEC90(work->dialog);
    work->dialog = 0;
}
